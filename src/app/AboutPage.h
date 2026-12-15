// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QHBoxLayout>
#include <QLabel>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>

#include <memory>

namespace NEnergy {

// "About NEnergy" inside the main window: version, author and licence text.
class AboutPage : public QWidget
{
    Q_OBJECT

public:
    // Builds the page.
    AboutPage();

Q_SIGNALS:
    // "Back" or Escape was used.
    void closeRequested();

protected:
    // Escape closes the page.
    void keyPressEvent(QKeyEvent *event) override;

private:
    std::unique_ptr<QVBoxLayout> m_layout;
    std::unique_ptr<QHBoxLayout> m_headerLayout;
    std::unique_ptr<QVBoxLayout> m_textLayout;
    std::unique_ptr<QLabel> m_icon;
    std::unique_ptr<QLabel> m_name;
    std::unique_ptr<QLabel> m_details;
    std::unique_ptr<QLabel> m_licenseTitle;
    std::unique_ptr<QPlainTextEdit> m_licenseText;
    std::unique_ptr<QPushButton> m_backButton;
};

} // namespace NEnergy
