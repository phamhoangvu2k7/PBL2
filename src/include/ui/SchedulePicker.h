#ifndef SCHEDULE_PICKER_H
#define SCHEDULE_PICKER_H

#include <QWidget>
#include <QVector>
#include <QString>
#include "../entities/Schedule.h"

class QVBoxLayout;
class QFrame;
class QLabel;
class QPushButton;
class QComboBox;

class SchedulePicker : public QWidget {
    Q_OBJECT

public:
    explicit SchedulePicker(QWidget* parent = nullptr);

    bool getSchedule(Schedule& out, QString* error = nullptr) const;

    void reset();

private:
    struct SlotRow {
        QFrame* frame;
        QLabel* title;
        QPushButton* dayButtons[Schedule::DAY_COUNT];
        QComboBox* startCombo;
        QComboBox* endCombo;
        QPushButton* removeButton;
    };

    QVBoxLayout* rowsLayout;
    QPushButton* addButton;
    QLabel* previewLabel;
    QVector<SlotRow*> rows;

    SlotRow* createRow();
    void addRow();
    void removeRow(SlotRow* row);
    void renumberRows();
    void updatePreview();
};

#endif
