#ifndef MAIN_WINDOW_H
#define MAIN_WINDOW_H

#include <QMainWindow>
#include <QTabWidget>
#include <QTableWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QComboBox>
#include <QGroupBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMessageBox>
#include "../services/CenterService.h"
#include "../services/AuthService.h"

class SchedulePicker;
class QPlainTextEdit;
class QDateEdit;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(AuthService* auth, CenterService& service, QWidget* parent = nullptr);
    ~MainWindow();

private:
    CenterService& service;
    AuthService* m_auth;
    QString m_currentRole;
    QString m_currentPersonId;
    QString m_currentName;
    bool m_profileMissing;

    QTabWidget* tabWidget;

    QTableWidget* studentTableWidget;
    QTableWidget* tutorTableWidget;
    QLabel* stGeneratedIdLabel;
    QLineEdit* stNameInput;
    QLineEdit* stGradeInput;
    QLineEdit* stPhoneInput;
    QLineEdit* stEmailInput;
    QLineEdit* stSubjectsInput;
    QLineEdit* stBudgetInput;

    QLabel* tuGeneratedIdLabel;
    QLineEdit* tuNameInput;
    QLineEdit* tuPhoneInput;
    QLineEdit* tuEmailInput;
    QLineEdit* tuSubjectsInput;
    QLineEdit* tuExpInput;

    QLineEdit* searchSubjectInput;
    QTableWidget* availableClassesTable;
    QLineEdit* selectedClassIdInput;
    QLabel* bookingActorLabel;
    QComboBox* bookingStudentCombo;
    QPushButton* btnBook;

    QLabel* tutorActorLabel;
    QComboBox* tutorActorCombo;
    QLineEdit* openSubjectInput;
    SchedulePicker* schedulePicker;
    QLineEdit* openFeeInput;
    QDateEdit* openStartDateInput;
    QDateEdit* openEndDateInput;
    QTableWidget* pendingRequestsTable;

    QLabel* pfIdLabel;
    QLineEdit* pfName;
    QLineEdit* pfPhone;
    QLineEdit* pfEmail;
    QComboBox* pfGender;
    QLineEdit* pfDob;
    QLineEdit* pfAddress;
    QLineEdit* pfSubjects;
    QLineEdit* pfSchedule;
    QLineEdit* pfGrade;
    QLineEdit* pfBudget;
    QLineEdit* pfQualification;
    QLineEdit* pfExp;
    QPlainTextEdit* pfAchievements;
    QPushButton* btnSaveProfile;
    QPushButton* btnResetProfile;

    QLabel* userInfoLabel;

    QGroupBox* myClassesBox;
    QGroupBox* contractsBox;
    QTableWidget* myClassesTable;
    QTableWidget* contractsTableWidget;
    QPushButton* btnDeleteClass;
    QPushButton* btnCancelBooking;
    QPushButton* btnRequestEnd;
    QPushButton* btnConfirmEnd;
    QPushButton* btnCancelEnd;
    QPushButton* btnAdminEnd;

    void setupUi();
    QWidget* createUsersTab();
    QWidget* createBookingTab();
    QWidget* createTutorTab();
    QWidget* createOverviewTab();
    QWidget* createProfileTab();
    void applyStyles();
    void applyRolePermissions();

    QString actingStudentId() const;
    QString actingTutorId() const;

    void populateActorCombos();
    QString identityText() const;
    void showTutorProfile(const QString& tutorId);
    void showStudentProfile(const QString& studentId);
    void refreshIdentity();
    void refreshPendingRequests();
    void refreshMyClasses();
    void refreshContracts();
    void updateClassActions();
    void updateContractActions();
    static QString selectedCell(QTableWidget* table, int col);
    bool confirm(const QString& title, const QString& text);
    void deletePerson(bool isTutor);

public:
    void onLogout();

private slots:
    void onAddStudent();
    void onAddTutor();
    void onSearchAvailableClasses();
    void onResetSearchAvailableClasses();
    void onAvailableClassSelected(int row, int col);
    void onBookClass();
    void onOpenClass();
    void onApproveRequest();
    void onRejectRequest();
    void onDeleteClass();
    void onCancelBooking();
    void onRequestEndContract();
    void onConfirmEndContract();
    void onCancelEndRequest();
    void onAdminEndContract();
    void onDeleteStudent();
    void onDeleteTutor();
    void loadProfileForm();
    void onSaveProfile();
    void refreshAllTables();
};

#endif
