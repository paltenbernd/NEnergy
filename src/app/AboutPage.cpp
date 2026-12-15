// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#include "AboutPage.h"

#include "AppInfo.h"

#include <QFile>
#include "UiHelpers.h"

#include <QIcon>
#include <QKeyEvent>

namespace NEnergy {

// Icon, name, version, author and the full GPL text from the resources.
AboutPage::AboutPage()
    : m_layout(std::make_unique<QVBoxLayout>())
    , m_headerLayout(std::make_unique<QHBoxLayout>())
    , m_textLayout(std::make_unique<QVBoxLayout>())
    , m_icon(std::make_unique<QLabel>())
    , m_name(std::make_unique<QLabel>())
    , m_details(std::make_unique<QLabel>())
    , m_licenseTitle(std::make_unique<QLabel>(tr("License")))
    , m_licenseText(std::make_unique<QPlainTextEdit>())
    , m_backButton(std::make_unique<QPushButton>(tr("Back")))
{
    setLayout(m_layout.get());
    m_layout->setContentsMargins(32, 24, 32, 20);

    m_icon->setPixmap(UiHelpers::applicationIcon().pixmap(96, 96));
    m_name->setText(QStringLiteral("<span style=\"font-size: 22pt; font-weight: 700;\">%1</span><br/>%2")
                        .arg(AppInfo::name(), tr("Neighbourhood Energy")));
    m_details->setTextFormat(Qt::RichText);
    m_details->setOpenExternalLinks(true);
    m_details->setWordWrap(true);
    m_details->setText(QStringLiteral("<p>%1</p><p>%2<br/>%3</p><p>%4</p>")
                           .arg(tr("Version %1").arg(AppInfo::version()),
                                tr("Simulation of a neighborhood energy grid in which houses with solar panels sell "
                                   "their surplus to their neighbors."),
                                tr("Author: %1 &lt;<a href=\"mailto:%2\">%2</a>&gt;")
                                    .arg(AppInfo::author(), AppInfo::authorEmail()),
                                tr("This program is free software: you can redistribute it and/or modify it under "
                                   "the terms of the GNU General Public License as published by the Free Software "
                                   "Foundation, either version 3 of the License, or (at your option) any later "
                                   "version (%1).")
                                    .arg(AppInfo::license())));

    m_textLayout->addWidget(m_name.get());
    m_textLayout->addWidget(m_details.get());
    m_headerLayout->addWidget(m_icon.get(), 0, Qt::AlignTop);
    m_headerLayout->addLayout(m_textLayout.get(), 1);

    QFile license(QStringLiteral(":/licenses/GPL-3.0-or-later.txt"));
    if (license.open(QIODevice::ReadOnly)) {
        m_licenseText->setPlainText(QString::fromUtf8(license.readAll()));
    }
    m_licenseText->setReadOnly(true);
    m_licenseText->setLineWrapMode(QPlainTextEdit::NoWrap);
    QFont fixed = m_licenseText->font();
    fixed.setFamily(QStringLiteral("monospace"));
    fixed.setStyleHint(QFont::Monospace);
    m_licenseText->setFont(fixed);
    QFont bold = m_licenseTitle->font();
    bold.setBold(true);
    m_licenseTitle->setFont(bold);

    m_layout->addLayout(m_headerLayout.get());
    m_layout->addWidget(m_licenseTitle.get());
    m_layout->addWidget(m_licenseText.get(), 1);
    m_layout->addWidget(m_backButton.get(), 0, Qt::AlignRight);

    connect(m_backButton.get(), &QPushButton::clicked, this, &AboutPage::closeRequested);
}

// Escape behaves like "Back".
void AboutPage::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Escape) {
        Q_EMIT closeRequested();
        event->accept();
        return;
    }
    QWidget::keyPressEvent(event);
}

} // namespace NEnergy
