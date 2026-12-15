// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Tests of the notification rules and of the notification center.

#include "NotificationCenter.h"
#include "NotificationPolicy.h"

#include <QSignalSpy>
#include <QtTest>

#include <memory>
#include <vector>

using namespace NEnergy;

// Records notifications instead of showing them.
class FakeNotifier : public AbstractNotifier
{
public:
    // One recorded notification.
    struct Entry {
        NotificationType type;
        QString title;
        QString body;
    };

    // Records the notification and returns the configured result.
    bool notify(NotificationType type, const QString &title, const QString &body) override
    {
        entries.push_back({type, title, body});
        return deliver;
    }

    // Returns the configured availability.
    bool isAvailable() const override
    {
        return deliver;
    }

    std::vector<Entry> entries;
    bool deliver = true;
};

// Notification tests.
class TestNotifications : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    // Uses the C locale for predictable number formatting.
    void initTestCase();

    // Crossing the threshold upwards and downwards is detected.
    void policyDetectsThresholdCrossing();
    // Changes between surplus and deficit are detected when enabled.
    void policyDetectsNetFlowFlip();
    // Jumps, invalid grids and disabled types produce no events.
    void policyIgnoresIrrelevantChanges();
    // Only consecutive days (incl. 365 -> 1) are compared.
    void policyConsecutiveDays();
    // The cooldown suppresses floods; test notifications bypass it.
    void policyCooldown();
    // The master switch disables everything except the test.
    void policyMasterSwitch();

    // The center turns day changes into localized texts.
    void centerSendsDayEvents();
    // Year completion and settings changes.
    void centerYearAndSettings();
    // Failed deliveries are reported for the status bar fallback.
    void centerReportsFailures();
    // resetDayTracking() prevents comparisons with stale days.
    void centerResetTracking();

private:
    // Creates a day state with a valid grid.
    static DayState day(int number, double buyerPrice, double netFlow);
};

// C locale: "0.30" instead of "0,30".
void TestNotifications::initTestCase()
{
    QLocale::setDefault(QLocale::c());
}

// Builds a DayState.
DayState TestNotifications::day(int number, double buyerPrice, double netFlow)
{
    DayState state;
    state.day = number;
    state.validGrid = true;
    state.buyerPrice = buyerPrice;
    state.netFlow = netFlow;
    return state;
}

// 0.24 -> 0.30 rises above 0.25, 0.30 -> 0.25 falls below (0.25 is not above).
void TestNotifications::policyDetectsThresholdCrossing()
{
    NotificationPolicy policy;
    std::vector<NotificationEvent> events = policy.evaluateDayChange(day(10, 0.24, 5), day(11, 0.30, 5));
    QCOMPARE(events.size(), std::size_t(1));
    QCOMPARE(events[0].type, NotificationType::PriceThreshold);
    QVERIFY(events[0].rising);
    QCOMPARE(events[0].value, 0.30);

    events = policy.evaluateDayChange(day(11, 0.30, 5), day(12, 0.25, 5));
    QCOMPARE(events.size(), std::size_t(1));
    QVERIFY(!events[0].rising);

    events = policy.evaluateDayChange(day(12, 0.26, 5), day(13, 0.29, 5));
    QVERIFY(events.empty());
}

// Net flow flips are reported only if enabled (default: off).
void TestNotifications::policyDetectsNetFlowFlip()
{
    NotificationSettings settings;
    NotificationPolicy policy(settings);
    QVERIFY(policy.evaluateDayChange(day(1, 0.2, -3), day(2, 0.2, 4)).empty());

    settings.netFlowFlip = true;
    policy.setSettings(settings);
    std::vector<NotificationEvent> events = policy.evaluateDayChange(day(1, 0.2, -3), day(2, 0.2, 4));
    QCOMPARE(events.size(), std::size_t(1));
    QCOMPARE(events[0].type, NotificationType::NetFlowFlip);
    QVERIFY(events[0].rising);

    events = policy.evaluateDayChange(day(2, 0.2, 0.0), day(3, 0.2, -0.1));
    QCOMPARE(events.size(), std::size_t(1));
    QVERIFY(!events[0].rising);
}

// No events for invalid grids, missing prices or disabled types.
void TestNotifications::policyIgnoresIrrelevantChanges()
{
    NotificationPolicy policy;
    DayState invalid = day(2, 0.5, 1);
    invalid.validGrid = false;
    QVERIFY(policy.evaluateDayChange(day(1, 0.1, 1), invalid).empty());
    QVERIFY(policy.evaluateDayChange(day(1, -1.0, 1), day(2, 0.5, 1)).empty());

    NotificationSettings settings;
    settings.priceThreshold = false;
    policy.setSettings(settings);
    QVERIFY(policy.evaluateDayChange(day(1, 0.1, 1), day(2, 0.5, 1)).empty());
}

// Neighbouring days only.
void TestNotifications::policyConsecutiveDays()
{
    QVERIFY(NotificationPolicy::areConsecutive(1, 2));
    QVERIFY(NotificationPolicy::areConsecutive(365, 1));
    QVERIFY(!NotificationPolicy::areConsecutive(2, 1));
    QVERIFY(!NotificationPolicy::areConsecutive(10, 40));
    NotificationPolicy policy;
    QVERIFY(policy.evaluateDayChange(day(10, 0.1, 1), day(40, 0.5, 1)).empty());
    QCOMPARE(policy.evaluateDayChange(day(365, 0.1, 1), day(1, 0.5, 1)).size(), std::size_t(1));
}

// Same type within the cooldown is suppressed; other types are independent.
void TestNotifications::policyCooldown()
{
    NotificationPolicy policy;
    policy.setCooldownMs(1000);
    QVERIFY(policy.acquire(NotificationType::PriceThreshold, 10000));
    QVERIFY(!policy.acquire(NotificationType::PriceThreshold, 10500));
    QVERIFY(policy.acquire(NotificationType::SettingsChanged, 10500));
    QVERIFY(policy.acquire(NotificationType::PriceThreshold, 11000));
    QVERIFY(policy.acquire(NotificationType::Test, 11001));
    QVERIFY(policy.acquire(NotificationType::Test, 11002));
    policy.setCooldownMs(-5);
    QVERIFY(policy.acquire(NotificationType::PriceThreshold, 11000));
}

// enabled = false blocks all regular types.
void TestNotifications::policyMasterSwitch()
{
    NotificationSettings settings;
    settings.enabled = false;
    settings.netFlowFlip = true;
    NotificationPolicy policy(settings);
    QVERIFY(!policy.acquire(NotificationType::SimulationFinished, 1));
    QVERIFY(!policy.acquire(NotificationType::SettingsChanged, 1));
    QVERIFY(policy.evaluateDayChange(day(1, 0.1, -1), day(2, 0.5, 1)).empty());
    QVERIFY(policy.acquire(NotificationType::Test, 1));
    QVERIFY(!settings.allows(NotificationType::PriceThreshold));
    QVERIFY(settings.allows(NotificationType::Test));
}

// A sequence of days produces exactly one price notification.
void TestNotifications::centerSendsDayEvents()
{
    std::shared_ptr<FakeNotifier> notifier = std::make_shared<FakeNotifier>();
    NotificationCenter center(notifier);
    center.setCooldownMs(0);
    QSignalSpy shown(&center, &NotificationCenter::notificationShown);
    center.dayDisplayed(day(100, 0.20, 1));
    center.dayDisplayed(day(101, 0.21, 1));
    DayState withYear = day(102, 0.30, 1);
    withYear.year = 2026;
    center.dayDisplayed(withYear);
    QCOMPARE(notifier->entries.size(), std::size_t(1));
    QCOMPARE(notifier->entries[0].type, NotificationType::PriceThreshold);
    QCOMPARE(notifier->entries[0].title, QStringLiteral("Grid price above threshold"));
    QVERIFY(notifier->entries[0].body.contains(QStringLiteral("0.30")));
    QVERIFY(notifier->entries[0].body.contains(QStringLiteral("0.25")));
    QVERIFY(notifier->entries[0].body.contains(QStringLiteral("12. April 2026")));
    QCOMPARE(shown.count(), 1);
}

// Texts for the remaining event types; disabled types are suppressed.
void TestNotifications::centerYearAndSettings()
{
    std::shared_ptr<FakeNotifier> notifier = std::make_shared<FakeNotifier>();
    NotificationCenter center(notifier);
    center.setCooldownMs(0);
    center.yearCompleted(2026, 0.23, true);
    center.yearCompleted(2027, -1.0, false);
    center.settingsChanged(QStringLiteral("House 7 joined the grid."));
    center.sendTestNotification();
    QCOMPARE(notifier->entries.size(), std::size_t(4));
    QCOMPARE(notifier->entries[0].type, NotificationType::SimulationFinished);
    QVERIFY(notifier->entries[0].body.contains(QStringLiteral("0.23")));
    QVERIFY(notifier->entries[0].body.contains(QStringLiteral("2026")));
    QVERIFY(notifier->entries[1].body.contains(QStringLiteral("2027")));
    QVERIFY(!notifier->entries[1].body.contains(QStringLiteral("€")));
    QCOMPARE(notifier->entries[2].body, QStringLiteral("House 7 joined the grid."));
    QCOMPARE(notifier->entries[3].type, NotificationType::Test);

    NotificationSettings settings;
    settings.settingsChanged = false;
    settings.simulationFinished = false;
    center.setSettings(settings);
    QCOMPARE(center.settings(), settings);
    center.settingsChanged(QStringLiteral("ignored"));
    center.yearCompleted(2026, 0.2, true);
    QCOMPARE(notifier->entries.size(), std::size_t(4));
}

// notificationFailed() carries the texts if delivery fails.
void TestNotifications::centerReportsFailures()
{
    std::shared_ptr<FakeNotifier> notifier = std::make_shared<FakeNotifier>();
    notifier->deliver = false;
    NotificationCenter center(notifier);
    QVERIFY(!center.isAvailable());
    QSignalSpy failed(&center, &NotificationCenter::notificationFailed);
    QSignalSpy shown(&center, &NotificationCenter::notificationShown);
    center.sendTestNotification();
    QCOMPARE(failed.count(), 1);
    QCOMPARE(shown.count(), 0);
    QCOMPARE(failed.at(0).at(0).toString(), QStringLiteral("Test notification"));
}

// After a reset the first day is not compared with the old one.
void TestNotifications::centerResetTracking()
{
    std::shared_ptr<FakeNotifier> notifier = std::make_shared<FakeNotifier>();
    NotificationCenter center(notifier);
    center.setCooldownMs(0);
    center.dayDisplayed(day(50, 0.10, 1));
    center.resetDayTracking();
    center.dayDisplayed(day(51, 0.40, 1));
    QVERIFY(notifier->entries.empty());
    center.dayDisplayed(day(52, 0.10, 1));
    QCOMPARE(notifier->entries.size(), std::size_t(1));
    QCOMPARE(notifier->entries[0].title, QStringLiteral("Grid price below threshold"));
}

QTEST_GUILESS_MAIN(TestNotifications)
#include "tst_notifications.moc"
