// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later
//
// Tests of the simulation clock, the zoom controller and the
// single-instance guard.

#include "SimulationClock.h"
#include "SingleInstanceGuard.h"
#include "ZoomController.h"

#include <QSignalSpy>
#include <QUuid>
#include <QtTest>

using namespace NEnergy;

// Controller tests.
class TestControllers : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    // Days are clamped and only real changes are signalled.
    void clockClampsDays();
    // Manual steps stop at the year boundaries.
    void clockSteps();
    // Playback ticks wrap from 365 to 1 and report the completed year.
    void clockAdvanceWraps();
    // The simulated year can be set, is clamped and counts up on wrap.
    void clockYear();
    // play/pause/toggle and timer driven playback.
    void clockPlayback();

    // Factors are clamped to 0.5..2.0 and rounded to 0.1.
    void zoomNormalize();
    // Zoom in/out/reset with signals and limits.
    void zoomSteps();

    // A second instance is rejected and activates the first one.
    void singleInstance();
    // The default key is user specific and file system safe.
    void singleInstanceDefaultKey();
};

// setCurrentDay clamps to 1..365.
void TestControllers::clockClampsDays()
{
    SimulationClock clock(400);
    QCOMPARE(clock.currentDay(), 365);
    QSignalSpy spy(&clock, &SimulationClock::dayChanged);
    clock.setCurrentDay(-3);
    QCOMPARE(clock.currentDay(), 1);
    clock.setCurrentDay(1);
    QCOMPARE(spy.count(), 1);
    clock.setCurrentDay(200);
    QCOMPARE(spy.count(), 2);
    QCOMPARE(spy.last().at(0).toInt(), 200);
}

// stepForward/stepBackward do not wrap.
void TestControllers::clockSteps()
{
    SimulationClock clock(364);
    clock.stepForward();
    clock.stepForward();
    QCOMPARE(clock.currentDay(), 365);
    clock.setCurrentDay(2);
    clock.stepBackward();
    clock.stepBackward();
    QCOMPARE(clock.currentDay(), 1);
}

// advance() at 365 goes to 1 and emits yearCompleted().
void TestControllers::clockAdvanceWraps()
{
    SimulationClock clock(364, 2026);
    QSignalSpy completed(&clock, &SimulationClock::yearCompleted);
    QSignalSpy changed(&clock, &SimulationClock::dayChanged);
    QSignalSpy yearChanged(&clock, &SimulationClock::yearChanged);
    clock.advance();
    QCOMPARE(clock.currentDay(), 365);
    QCOMPARE(completed.count(), 0);
    clock.advance();
    QCOMPARE(clock.currentDay(), 1);
    QCOMPARE(clock.year(), 2027);
    QCOMPARE(completed.count(), 1);
    QCOMPARE(completed.at(0).at(0).toInt(), 2026);
    QCOMPARE(yearChanged.count(), 1);
    QCOMPARE(changed.count(), 2);
}

// setYear() clamps to 1900..2999 and only signals real changes.
void TestControllers::clockYear()
{
    SimulationClock clock(1, 1800);
    QCOMPARE(clock.year(), SimulationClock::MinimumYear);
    QSignalSpy spy(&clock, &SimulationClock::yearChanged);
    clock.setYear(2030);
    QCOMPARE(clock.year(), 2030);
    clock.setYear(2030);
    QCOMPARE(spy.count(), 1);
    clock.setYear(5000);
    QCOMPARE(clock.year(), SimulationClock::MaximumYear);
    clock.setCurrentDay(365);
    clock.advance();
    QCOMPARE(clock.year(), SimulationClock::MaximumYear);
    QCOMPARE(clock.currentDay(), 1);
    QCOMPARE(SimulationClock().year(), SimulationClock::DefaultYear);
}

// The timer advances the day while playing.
void TestControllers::clockPlayback()
{
    SimulationClock clock(10);
    QSignalSpy playing(&clock, &SimulationClock::playingChanged);
    QCOMPARE(clock.intervalMs(), SimulationClock::DefaultIntervalMs);
    clock.setIntervalMs(1);
    QCOMPARE(clock.intervalMs(), 10);
    clock.toggle();
    QVERIFY(clock.isPlaying());
    clock.play();
    QCOMPARE(playing.count(), 1);
    QTRY_VERIFY_WITH_TIMEOUT(clock.currentDay() >= 13, 5000);
    clock.toggle();
    QVERIFY(!clock.isPlaying());
    clock.pause();
    QCOMPARE(playing.count(), 2);
    const int stopped = clock.currentDay();
    QTest::qWait(60);
    QCOMPARE(clock.currentDay(), stopped);
}

// normalize() behaviour.
void TestControllers::zoomNormalize()
{
    QCOMPARE(ZoomController::normalize(0.1), 0.5);
    QCOMPARE(ZoomController::normalize(5.0), 2.0);
    QCOMPARE(ZoomController::normalize(1.23), 1.2);
    QCOMPARE(ZoomController::normalize(1.26), 1.3);
    QCOMPARE(ZoomController::normalize(std::nan("")), 1.0);
    ZoomController zoom(3.0);
    QCOMPARE(zoom.factor(), 2.0);
}

// Stepping through the range.
void TestControllers::zoomSteps()
{
    ZoomController zoom;
    QSignalSpy spy(&zoom, &ZoomController::factorChanged);
    QCOMPARE(zoom.percent(), 100);
    zoom.zoomIn();
    QCOMPARE(zoom.factor(), 1.1);
    QCOMPARE(zoom.percent(), 110);
    for (int i = 0; i < 20; ++i) {
        zoom.zoomIn();
    }
    QCOMPARE(zoom.factor(), 2.0);
    QVERIFY(!zoom.canZoomIn());
    QVERIFY(zoom.canZoomOut());
    zoom.reset();
    QCOMPARE(zoom.factor(), 1.0);
    for (int i = 0; i < 20; ++i) {
        zoom.zoomOut();
    }
    QCOMPARE(zoom.factor(), 0.5);
    QVERIFY(!zoom.canZoomOut());
    QCOMPARE(zoom.percent(), 50);
    const int signalCount = spy.count();
    zoom.setFactor(0.5);
    QCOMPARE(spy.count(), signalCount);
    QCOMPARE(signalCount, 1 + 9 + 1 + 5);
}

// First guard becomes primary, second is rejected and triggers activation.
void TestControllers::singleInstance()
{
    const QString key = QStringLiteral("nenergy-test-") + QUuid::createUuid().toString(QUuid::Id128).left(10);
    SingleInstanceGuard first(key);
    QVERIFY(first.tryToRun());
    QVERIFY(first.isPrimary());
    QCOMPARE(first.key(), key);
    QSignalSpy activation(&first, &SingleInstanceGuard::activationRequested);

    SingleInstanceGuard second(key);
    QVERIFY(!second.tryToRun());
    QVERIFY(!second.isPrimary());
    QTRY_COMPARE_WITH_TIMEOUT(activation.count(), 1, 5000);
}

// "nenergy-" followed by a short hash.
void TestControllers::singleInstanceDefaultKey()
{
    const QString key = SingleInstanceGuard::defaultKey();
    QVERIFY(key.startsWith(QStringLiteral("nenergy-")));
    QCOMPARE(key.size(), 8 + 12);
    QCOMPARE(key, SingleInstanceGuard::defaultKey());
}

QTEST_GUILESS_MAIN(TestControllers)
#include "tst_controllers.moc"
