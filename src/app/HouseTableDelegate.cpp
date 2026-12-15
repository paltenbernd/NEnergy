// SPDX-FileCopyrightText: 2026 Peter Altenbernd <peter.altenbernd@h-da.de>
// SPDX-License-Identifier: GPL-3.0-or-later

#include "HouseTableDelegate.h"

#include "HouseTableModel.h"
#include "SolarOrientation.h"

#include <QComboBox>
#include <QSpinBox>

#include <memory>

namespace NEnergy {

// Nothing to initialise.
HouseTableDelegate::HouseTableDelegate() = default;

// Combo box for the orientation, spin boxes for tilt, EVs and persons. The
// editor is created as a smart pointer and released only at the API boundary,
// where the view takes over the ownership.
QWidget *HouseTableDelegate::createEditor(QWidget *parent, const QStyleOptionViewItem &option,
                                          const QModelIndex &index) const
{
    switch (index.column()) {
    case HouseTableModel::OrientationColumn: {
        std::unique_ptr<QComboBox> editor = std::make_unique<QComboBox>(parent);
        for (const Orientation orientation : SolarOrientation::all()) {
            editor->addItem(SolarOrientation::displayName(orientation), SolarOrientation::code(orientation));
        }
        return editor.release();
    }
    case HouseTableModel::RoofTiltColumn: {
        std::unique_ptr<QSpinBox> editor = std::make_unique<QSpinBox>(parent);
        editor->setRange(static_cast<int>(SolarOrientation::MinimumTilt),
                         static_cast<int>(SolarOrientation::MaximumTilt));
        editor->setSuffix(QStringLiteral("°"));
        editor->setSingleStep(5);
        return editor.release();
    }
    case HouseTableModel::EvColumn:
    case HouseTableModel::PersonsColumn: {
        std::unique_ptr<QSpinBox> editor = std::make_unique<QSpinBox>(parent);
        editor->setRange(index.column() == HouseTableModel::EvColumn ? 0 : 1, 99);
        return editor.release();
    }
    default:
        return QStyledItemDelegate::createEditor(parent, option, index);
    }
}

// Selects the current orientation or sets the current number.
void HouseTableDelegate::setEditorData(QWidget *editor, const QModelIndex &index) const
{
    if (index.column() == HouseTableModel::OrientationColumn) {
        QComboBox &comboBox = static_cast<QComboBox &>(*editor);
        const int position = comboBox.findData(index.data(Qt::EditRole));
        comboBox.setCurrentIndex(position < 0 ? 0 : position);
        return;
    }
    if (index.column() == HouseTableModel::RoofTiltColumn || index.column() == HouseTableModel::EvColumn
        || index.column() == HouseTableModel::PersonsColumn) {
        static_cast<QSpinBox &>(*editor).setValue(index.data(Qt::EditRole).toInt());
        return;
    }
    QStyledItemDelegate::setEditorData(editor, index);
}

// Writes the orientation code or the number into the model.
void HouseTableDelegate::setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const
{
    if (index.column() == HouseTableModel::OrientationColumn) {
        model->setData(index, static_cast<QComboBox &>(*editor).currentData(), Qt::EditRole);
        return;
    }
    if (index.column() == HouseTableModel::RoofTiltColumn || index.column() == HouseTableModel::EvColumn
        || index.column() == HouseTableModel::PersonsColumn) {
        QSpinBox &spinBox = static_cast<QSpinBox &>(*editor);
        spinBox.interpretText();
        model->setData(index, spinBox.value(), Qt::EditRole);
        return;
    }
    QStyledItemDelegate::setModelData(editor, model, index);
}

} // namespace NEnergy
