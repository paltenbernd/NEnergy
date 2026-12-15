// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#include "IntroPage.h"

#include "UiHelpers.h"

#include <QIcon>
#include <QKeyEvent>

namespace NEnergy {

// Card with icon, title, explanation and buttons, centred on the page.
IntroPage::IntroPage()
    : m_layout(std::make_unique<QVBoxLayout>())
    , m_card(std::make_unique<QFrame>())
    , m_cardLayout(std::make_unique<QVBoxLayout>())
    , m_buttonLayout(std::make_unique<QHBoxLayout>())
    , m_icon(std::make_unique<QLabel>())
    , m_title(std::make_unique<QLabel>(tr("Neighborhood Energy Grid Simulation")))
    , m_text(std::make_unique<QLabel>())
    , m_closeButton(std::make_unique<QPushButton>(tr("Close")))
{
    setLayout(m_layout.get());
    m_card->setFrameShape(QFrame::StyledPanel);
    m_card->setFixedWidth(680);
    m_card->setLayout(m_cardLayout.get());
    m_cardLayout->setContentsMargins(32, 28, 32, 24);
    m_cardLayout->setSpacing(14);

    m_icon->setPixmap(UiHelpers::applicationIcon().pixmap(72, 72));
    m_icon->setAlignment(Qt::AlignCenter);
    QFont titleFont = m_title->font();
    titleFont.setPointSizeF(titleFont.pointSizeF() * 1.6);
    titleFont.setBold(true);
    m_title->setFont(titleFont);
    m_title->setAlignment(Qt::AlignCenter);
    m_title->setWordWrap(true);

    m_text->setWordWrap(true);
    m_text->setTextFormat(Qt::RichText);
    m_text->setText(QStringLiteral("<p>%1</p><p>%2</p><p>%3</p><p>%4</p>")
                        .arg(tr("This simulation models a neighborhood energy grid over the course of an entire "
                                "year. Each selected day represents one simulated day with changing weather "
                                "conditions, solar energy generation, household consumption, and dynamic energy "
                                "prices."),
                             tr("Houses with solar panels can generate and sell surplus energy, while houses "
                                "without solar panels can buy energy from the shared neighborhood grid instead of "
                                "relying only on external providers."),
                             tr("Click on houses to <b>add</b> them to or <b>remove</b> them from the grid. "
                                "The play button starts and pauses the simulation."),
                             tr("Settings are loaded from and saved to settings files (JSON) with "
                                "<b>File → Load Settings</b> and <b>File → Save Settings</b>.")));

    // Word-wrapped labels do not report their height inside centred layouts,
    // therefore the height for the fixed card width is set explicitly.
    m_text->setMinimumHeight(m_text->heightForWidth(680 - 64) + 8);
    m_title->setMinimumHeight(m_title->heightForWidth(680 - 64));

    m_buttonLayout->addStretch(1);
    m_buttonLayout->addWidget(m_closeButton.get());
    m_closeButton->setDefault(true);

    m_cardLayout->addWidget(m_icon.get());
    m_cardLayout->addWidget(m_title.get());
    m_cardLayout->addWidget(m_text.get());
    m_cardLayout->addLayout(m_buttonLayout.get());

    m_layout->addStretch(1);
    m_layout->addWidget(m_card.get(), 0, Qt::AlignHCenter);
    m_layout->addStretch(2);

    connect(m_closeButton.get(), &QPushButton::clicked, this, &IntroPage::closeRequested);
}

// Escape behaves like "Close".
void IntroPage::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Escape) {
        Q_EMIT closeRequested();
        event->accept();
        return;
    }
    QWidget::keyPressEvent(event);
}

} // namespace NEnergy
