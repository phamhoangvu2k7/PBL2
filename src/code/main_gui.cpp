#include <QApplication>
#include "../include/ui/MainWindow.h"
#include "../include/ui/LoginWindow.h"
#include "../include/services/AuthService.h"
#include "../include/services/CenterService.h"
#include "../include/services/DemoData.h"
#include "../include/repositories/AccountRepository.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    AccountRepository accountRepo("src/data/accounts.txt");
    StudentRepository studentRepo("src/data/center_students.txt");
    TutorRepository tutorRepo("src/data/center_tutors.txt");
    ClassRepository classRepo("src/data/center_classes.txt");
    ContractRepository contractRepo("src/data/center_contracts.txt");
    accountRepo.load();

    AuthService auth(accountRepo);
    CenterService center(studentRepo, tutorRepo, classRepo, contractRepo);

    if (!center.nap_du_lieu()) {
        tao_du_lieu_mau(center);
    }

    LoginWindow loginWin(auth);
    if (loginWin.exec() != QDialog::Accepted) {
        return 0; 
    }

    MainWindow* mainWin = new MainWindow(&auth, center);
    mainWin->show();
    return app.exec();
}
