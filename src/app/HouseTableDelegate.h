// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QStyledItemDelegate>

namespace NEnergy {

// Editors of the house table: a drop-down list with the eight compass
// directions for the orientation and spin boxes with sensible ranges for the
// roof tilt (0..90°), the number of EVs and the number of persons. All other
// cells use Qt's default editors.
class HouseTableDelegate : public QStyledItemDelegate
{
    Q_OBJECT

public:
    // Creates the delegate.
    HouseTableDelegate();

    // Creates the editor of a cell. Qt's delegate API transfers the
    // ownership of the returned editor to the view, which deletes it.
    QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option,
                          const QModelIndex &index) const override;

    // Loads the model value into the editor.
    void setEditorData(QWidget *editor, const QModelIndex &index) const override;

    // Writes the editor value back into the model.
    void setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const override;
};

} // namespace NEnergy
