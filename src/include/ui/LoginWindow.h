#ifndef LOGIN_WINDOW_H
#define LOGIN_WINDOW_H

#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QComboBox>
#include <QStackedWidget>
#include <QTimer>
#include "../services/AuthService.h"

class LoginWindow : public QDialog {
    Q_OBJECT

public:
    explicit LoginWindow(AuthService& auth, QWidget* parent = nullptr);
    ~LoginWindow();


private:
    AuthService& m_auth;

    QStackedWidget* stackedWidget;

    QLineEdit*   loginUsernameInput;
    QLineEdit*   loginPasswordInput;
    QLabel*      loginErrorLabel;
    QPushButton* btnLogin;
    QPushButton* btnGoRegister;
    QPushButton* btnGuest;

    QLineEdit*   regUsernameInput;
    QLineEdit*   regFullNameInput;
    QLineEdit*   regPhoneInput;
    QLineEdit*   regEmailInput;
    QLineEdit*   regPasswordInput;
    QLineEdit*   regConfirmInput;
    QComboBox*   regRoleCombo;
    QLabel*      regErrorLabel;
    QPushButton* btnRegister;
    QPushButton* btnGoLogin;

    void setupUi();
    QWidget* createLoginPage();
    QWidget* createRegisterPage();
    void applyStyles();
    void resizeForPage(int pageIndex);
    QWidget* makeField(const QString& label, QWidget* input);

private slots:
    void onLogin();
    void onRegister();
    void onGuestMode();
    void onShowRegisterPage();
    void onShowLoginPage();
};

#endif
