#include "../../include/helper/UiHelper.h"
#include <QColor>
#include <QFont>

QString UiHelper::sang_qstring(const std::string& s) {
    return QString::fromStdString(s);
}

QString UiHelper::ten_kem_ma(const std::string& name, const std::string& id) {
    return name.empty() ? sang_qstring(id) : sang_qstring(name) + " (" + sang_qstring(id) + ")";
}

QTableWidgetItem* UiHelper::o_bang(const QString& text) {
    return new QTableWidgetItem(text);
}

QTableWidgetItem* UiHelper::o_link_gia_su(const QString& text, const std::string& tutorId) {
    QTableWidgetItem* item = new QTableWidgetItem(text);
    item->setData(Qt::UserRole, sang_qstring(tutorId));
    item->setForeground(QColor("#1e2b4a"));
    QFont f = item->font();
    f.setUnderline(true);
    item->setFont(f);
    item->setToolTip("Click de xem ho so gia su");
    return item;
}

QTableWidgetItem* UiHelper::o_link_hoc_vien(const QString& text, const std::string& studentId) {
    QTableWidgetItem* item = new QTableWidgetItem(text);
    item->setData(Qt::UserRole, sang_qstring(studentId));
    item->setForeground(QColor("#1e2b4a"));
    QFont f = item->font();
    f.setUnderline(true);
    item->setFont(f);
    item->setToolTip("Click de xem ho so hoc vien");
    return item;
}
