// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>

#include <memory>

namespace NEnergy {

// Introduction shown inside the main window on request (Help menu or the
// "i" button); no extra window is opened. It is no longer shown at start-up:
// there the dialog for loading a settings file opens.
class IntroPage : public QWidget
{
    Q_OBJECT

public:
    // Builds the page.
    IntroPage();

Q_SIGNALS:
    // "Close" or Escape was used.
    void closeRequested();

protected:
    // Escape closes the page.
    void keyPressEvent(QKeyEvent *event) override;

private:
    std::unique_ptr<QVBoxLayout> m_layout;
    std::unique_ptr<QFrame> m_card;
    std::unique_ptr<QVBoxLayout> m_cardLayout;
    std::unique_ptr<QHBoxLayout> m_buttonLayout;
    std::unique_ptr<QLabel> m_icon;
    std::unique_ptr<QLabel> m_title;
    std::unique_ptr<QLabel> m_text;
    std::unique_ptr<QPushButton> m_closeButton;
};

} // namespace NEnergy
