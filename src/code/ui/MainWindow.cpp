#include "../../include/ui/MainWindow.h"
#include "../../include/ui/LoginWindow.h"
#include "../../include/ui/SchedulePicker.h"
#include "../../include/services/DongBoProfile.h"
#include "../../include/services/AdminService.h"
#include "../../include/helper/Validator.h"
#include "../../include/helper/UiHelper.h"
#include "../../include/dsa/DoublyLinkedList.h"
#include <QApplication>
#include <QGroupBox>
#include <QFormLayout>
#include <QSplitter>
#include <QScrollArea>
#include <QSignalBlocker>
#include <QPlainTextEdit>
#include <QDialog>
#include <QDialogButtonBox>
#include <QStatusBar>
#include <QMenuBar>
#include <QToolBar>
#include <QTabBar>
#include <QFont>
#include <QAction>
#include <QInputDialog>
#include <QColor>
#include <QDateEdit>
#include <QDate>

MainWindow::MainWindow(AuthService* auth, CenterService& svc, QWidget* parent)
    : QMainWindow(parent), service(svc), m_auth(auth), m_currentRole("Guest"),
      m_currentPersonId(""), m_currentName("Khach"), m_profileMissing(false) {
    setAttribute(Qt::WA_DeleteOnClose);

    if (m_auth && m_auth->da_dang_nhap()) {
        dong_bo_ho_so(*m_auth, service);

        m_currentRole     = UiHelper::sang_qstring(m_auth->vai_tro_hien_tai());
        m_currentPersonId = UiHelper::sang_qstring(m_auth->ma_nguoi_hien_tai());
        m_currentName     = UiHelper::sang_qstring(m_auth->ten_hien_tai());

        std::string pid = m_currentPersonId.toStdString();
        if (m_currentRole == "Student") {
            Student* st = service.tim_hoc_vien(pid);
            if (st) m_currentName = UiHelper::sang_qstring(st->get_ho_ten());
            else m_profileMissing = true;
        } else if (m_currentRole == "Tutor") {
            Tutor* tu = service.tim_gia_su(pid);
            if (tu) m_currentName = UiHelper::sang_qstring(tu->get_ho_ten());
            else m_profileMissing = true;
        }
    }

    setupUi();
    applyStyles();
    refreshAllTables();
    applyRolePermissions();
}

MainWindow::~MainWindow() {}

void MainWindow::setupUi() {
    setWindowTitle("He Thong Quan Ly Trung Tam Gia Su - PBL2");
    resize(1200, 780);

    tabWidget = new QTabWidget(this);
    tabWidget->addTab(createUsersTab(),    "Quan Ly Nguoi Dung");
    tabWidget->addTab(createBookingTab(),  "Tim Kiem && Dang Ky");
    tabWidget->addTab(createTutorTab(),    "Gia Su && Phe Duyet");
    tabWidget->addTab(createOverviewTab(), "Lop Cua Toi && Hop Dong");
    tabWidget->addTab(createProfileTab(),  "Ho So Ca Nhan");
#ifdef Q_OS_MACOS
    tabWidget->tabBar()->setElideMode(Qt::ElideNone);
    tabWidget->tabBar()->setExpanding(false);
    QFont tabFont = tabWidget->tabBar()->font();
    tabFont.setPixelSize(13);
    tabFont.setWeight(QFont::DemiBold);
    tabWidget->tabBar()->setFont(tabFont);
#endif

    setCentralWidget(tabWidget);

    QToolBar* toolBar = addToolBar("Main Toolbar");
    toolBar->setMovable(false);
    toolBar->setFloatable(false);

    userInfoLabel = new QLabel();
    userInfoLabel->setObjectName("toolbarLabel");
    userInfoLabel->setText(identityText());
    toolBar->addWidget(userInfoLabel);

    QWidget* spacer = new QWidget();
    spacer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    toolBar->addWidget(spacer);

    QPushButton* btnLogout = new QPushButton("Dang Xuat");
    btnLogout->setObjectName("btnLogout");
    btnLogout->setCursor(Qt::PointingHandCursor);
    connect(btnLogout, &QPushButton::clicked, this, &MainWindow::onLogout);
    toolBar->addWidget(btnLogout);

    QString statusMsg = (m_currentRole == "Guest")
        ? "Che do Khach - Chi xem, khong the dang ky hay thao tac."
        : "Da dang nhap voi vai tro: " + m_currentRole + "   |   Ma dinh danh: " + m_currentPersonId;
    if (m_profileMissing) {
        statusMsg = "Tai khoan chua co ho so " + m_currentPersonId +
                    " (thieu SDT/email hop le). Lien he Admin de bo sung thong tin.";
    }
    statusBar()->showMessage(statusMsg);
}

void MainWindow::applyStyles() {
    QString qss = R"(
        QMainWindow {
            background-color: #f8fafc;
            font-size: 13px;
        }
        QToolBar {
            background-color: #1e293b;
            border-bottom: 1px solid #334155;
            padding: 4px 8px;
            spacing: 6px;
        }
        QLabel#toolbarLabel {
            color: #e2e8f0;
            font-size: 13px;
        }
        QPushButton#btnLogout {
            background-color: #dc2626;
            color: white;
            border: none;
            border-radius: 6px;
            padding: 6px 20px;
            font-weight: bold;
            font-size: 13px;
        }
        QPushButton#btnLogout:hover { background-color: #b91c1c; }
        QTabWidget::pane {
            border: 1px solid #e2e8f0;
            background: #ffffff;
            border-radius: 0 6px 6px 6px;
            top: -1px;
        }
        QTabBar::tab {
            background: #e2e8f0;
            color: #475569;
            padding: 10px 24px;
            margin-right: 3px;
            border-top-left-radius: 6px;
            border-top-right-radius: 6px;
            font-weight: 600;
            font-size: 13px;
        }
        QTabBar::tab:selected {
            background: #1e2b4a;
            color: #ffffff;
        }
        QTabBar::tab:hover:!selected {
            background: #cbd5e1;
        }
        QGroupBox {
            font-weight: bold;
            font-size: 13px;
            color: #1e293b;
            border: 1px solid #e2e8f0;
            border-radius: 8px;
            margin-top: 14px;
            padding-top: 18px;
            background-color: #ffffff;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            left: 12px;
            padding: 0 6px;
            color: #1e2b4a;
        }
        QLineEdit, QComboBox {
            border: 1.5px solid #cbd5e1;
            border-radius: 6px;
            padding: 7px 12px;
            background-color: #f8fafc;
            color: #0f172a;
            min-height: 34px;
            font-size: 13px;
        }
        QLineEdit:focus, QComboBox:focus {
            border-color: #1e2b4a;
            background-color: #ffffff;
        }
        QLineEdit[readOnly="true"] {
            background-color: #f1f5f9;
            color: #64748b;
        }
        QPushButton {
            background-color: #1e2b4a;
            color: #ffffff;
            border-radius: 6px;
            padding: 8px 18px;
            font-weight: bold;
            font-size: 13px;
            border: none;
        }
        QPushButton:hover { background-color: #2b3b61; }
        QPushButton:pressed { background-color: #16203a; }
        QPushButton#btnSuccess { background-color: #059669; color: #ffffff; }
        QPushButton#btnSuccess:hover { background-color: #047857; }
        QPushButton#btnDanger { background-color: #dc2626; color: #ffffff; }
        QPushButton#btnDanger:hover { background-color: #b91c1c; }
        QPushButton#btnSecondary { background-color: #64748b; color: #ffffff; }
        QPushButton#btnSecondary:hover { background-color: #475569; }
        QPushButton:disabled, QPushButton#btnSuccess:disabled,
        QPushButton#btnDanger:disabled, QPushButton#btnSecondary:disabled {
            background-color: #cbd5e1; color: #f1f5f9;
        }
        QTableWidget {
            background-color: #ffffff;
            border: 1px solid #e2e8f0;
            gridline-color: #f1f5f9;
            border-radius: 6px;
            selection-background-color: #dfe5f0;
            selection-color: #1e2b4a;
            font-size: 13px;
        }
        QHeaderView::section {
            background-color: #1e293b;
            color: #ffffff;
            padding: 9px 8px;
            border: none;
            font-weight: bold;
            font-size: 13px;
        }
        QLabel {
            font-size: 13px;
            color: #374151;
        }
        QStatusBar {
            background-color: #f1f5f9;
            color: #475569;
            font-size: 12px;
            border-top: 1px solid #e2e8f0;
        }
    )";
#ifdef Q_OS_MACOS
    qss.prepend("QTabWidget::tab-bar { alignment: left; }\n");
#endif
    qApp->setStyleSheet(qss);
}

QWidget* MainWindow::createUsersTab() {
    QWidget* tab = new QWidget();
    QHBoxLayout* mainLayout = new QHBoxLayout(tab);
    mainLayout->setSpacing(16);
    mainLayout->setContentsMargins(12, 12, 12, 12);

    QVBoxLayout* leftLayout = new QVBoxLayout();
    leftLayout->setSpacing(12);

    QGroupBox* stBox = new QGroupBox("Them Hoc Vien Moi");
    QFormLayout* stForm = new QFormLayout(stBox);
    stForm->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
    stForm->setFieldGrowthPolicy(QFormLayout::ExpandingFieldsGrow);
    stForm->setSpacing(10);

    stGeneratedIdLabel = new QLabel("(Tu dong sinh sau khi luu)");
    stGeneratedIdLabel->setStyleSheet("color:#1e2b4a;font-weight:600;font-style:italic;");
    stNameInput     = new QLineEdit(); stNameInput->setPlaceholderText("VD: Le Van C");
    stGradeInput    = new QLineEdit(); stGradeInput->setPlaceholderText("VD: 12");
    stPhoneInput    = new QLineEdit(); stPhoneInput->setPlaceholderText("VD: 0912345678");
    stEmailInput    = new QLineEdit(); stEmailInput->setPlaceholderText("VD: abc@gmail.com");
    stSubjectsInput = new QLineEdit(); stSubjectsInput->setPlaceholderText("VD: Toan, Ly");
    stBudgetInput   = new QLineEdit(); stBudgetInput->setPlaceholderText("VD: 150000");

    QPushButton* btnAddSt = new QPushButton("Luu Hoc Vien");
    btnAddSt->setObjectName("btnSuccess");

    stForm->addRow("Ma Hoc Vien:", stGeneratedIdLabel);
    stForm->addRow("Ho va Ten:",   stNameInput);
    stForm->addRow("Lop Hoc:",     stGradeInput);
    stForm->addRow("So DT:",       stPhoneInput);
    stForm->addRow("Email:",       stEmailInput);
    stForm->addRow("Mon hoc:",     stSubjectsInput);
    stForm->addRow("Hoc phi:",     stBudgetInput);
    stForm->addRow("",             btnAddSt);
    leftLayout->addWidget(stBox);

    QGroupBox* tuBox = new QGroupBox("Them Gia Su Moi");
    QFormLayout* tuForm = new QFormLayout(tuBox);
    tuForm->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
    tuForm->setFieldGrowthPolicy(QFormLayout::ExpandingFieldsGrow);
    tuForm->setSpacing(10);

    tuGeneratedIdLabel = new QLabel("(Tu dong sinh sau khi luu)");
    tuGeneratedIdLabel->setStyleSheet("color:#1e2b4a;font-weight:600;font-style:italic;");
    tuNameInput     = new QLineEdit(); tuNameInput->setPlaceholderText("VD: Nguyen Thi D");
    tuPhoneInput    = new QLineEdit(); tuPhoneInput->setPlaceholderText("VD: 0987654321");
    tuEmailInput    = new QLineEdit(); tuEmailInput->setPlaceholderText("VD: abc@gmail.com");
    tuSubjectsInput = new QLineEdit(); tuSubjectsInput->setPlaceholderText("VD: Toan, Hoa");
    tuExpInput      = new QLineEdit(); tuExpInput->setPlaceholderText("VD: 3");

    QPushButton* btnAddTu = new QPushButton("Luu Gia Su");
    btnAddTu->setObjectName("btnSuccess");

    tuForm->addRow("Ma Gia Su:", tuGeneratedIdLabel);
    tuForm->addRow("Ho va Ten:", tuNameInput);
    tuForm->addRow("So DT:",     tuPhoneInput);
    tuForm->addRow("Email:",     tuEmailInput);
    tuForm->addRow("Mon day:",   tuSubjectsInput);
    tuForm->addRow("KN (nam):",  tuExpInput);
    tuForm->addRow("",           btnAddTu);
    leftLayout->addWidget(tuBox);

    QVBoxLayout* rightLayout = new QVBoxLayout();
    rightLayout->setSpacing(12);

    QGroupBox* tableStBox = new QGroupBox("Danh Sach Hoc Vien");
    QVBoxLayout* v1 = new QVBoxLayout(tableStBox);
    studentTableWidget = new QTableWidget();
    studentTableWidget->setColumnCount(10);
    studentTableWidget->setHorizontalHeaderLabels({"Ma SV", "Ho Ten", "Gioi Tinh", "Ngay Sinh", "Lop", "SDT",
                                                   "Email", "Dia Chi", "Mon Hoc", "Hoc Phi Mong Muon"});
    studentTableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    studentTableWidget->horizontalHeader()->setStretchLastSection(true);
    studentTableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    studentTableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    studentTableWidget->setSelectionMode(QAbstractItemView::SingleSelection);
    v1->addWidget(studentTableWidget);
    QPushButton* btnDeleteSt = new QPushButton("Xoa Hoc Vien");
    btnDeleteSt->setObjectName("btnDanger");
    v1->addWidget(btnDeleteSt, 0, Qt::AlignRight);
    rightLayout->addWidget(tableStBox);

    QGroupBox* tableTuBox = new QGroupBox("Danh Sach Gia Su");
    QVBoxLayout* v2 = new QVBoxLayout(tableTuBox);
    tutorTableWidget = new QTableWidget();
    tutorTableWidget->setColumnCount(11);
    tutorTableWidget->setHorizontalHeaderLabels({"Ma GS", "Ho Ten", "Gioi Tinh", "Ngay Sinh", "SDT", "Email",
                                                 "Dia Chi", "Mon Day", "Bang Cap", "Kinh Nghiem", "Thanh Tich"});
    tutorTableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    tutorTableWidget->horizontalHeader()->setStretchLastSection(true);
    tutorTableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    tutorTableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tutorTableWidget->setSelectionMode(QAbstractItemView::SingleSelection);
    v2->addWidget(tutorTableWidget);
    QPushButton* btnDeleteTu = new QPushButton("Xoa Gia Su");
    btnDeleteTu->setObjectName("btnDanger");
    v2->addWidget(btnDeleteTu, 0, Qt::AlignRight);
    rightLayout->addWidget(tableTuBox);

    mainLayout->addLayout(leftLayout, 38);
    mainLayout->addLayout(rightLayout, 62);

    connect(btnAddSt, &QPushButton::clicked, this, &MainWindow::onAddStudent);
    connect(btnAddTu, &QPushButton::clicked, this, &MainWindow::onAddTutor);
    connect(btnDeleteSt, &QPushButton::clicked, this, &MainWindow::onDeleteStudent);
    connect(btnDeleteTu, &QPushButton::clicked, this, &MainWindow::onDeleteTutor);

    return tab;
}

QWidget* MainWindow::createBookingTab() {
    QWidget* tab = new QWidget();
    QVBoxLayout* layout = new QVBoxLayout(tab);
    layout->setSpacing(12);
    layout->setContentsMargins(12, 12, 12, 12);

    QGroupBox* searchBox = new QGroupBox("Tra Cuu Khung Gio Theo Mon (Chi hien thi ca hoc AVAILABLE)");
    QHBoxLayout* hSearch = new QHBoxLayout(searchBox);
    hSearch->setSpacing(10);
    searchSubjectInput = new QLineEdit();
    searchSubjectInput->setPlaceholderText("Nhap mon can tim (VD: Toan, Vat Ly, Hoa)...");
    QPushButton* btnSearch = new QPushButton("Tim Kiem");
    QPushButton* btnReset  = new QPushButton("Tat Ca Ca Trong");
    btnReset->setObjectName("btnSecondary");
    hSearch->addWidget(new QLabel("Mon hoc:"));
    hSearch->addWidget(searchSubjectInput, 1);
    hSearch->addWidget(btnSearch);
    hSearch->addWidget(btnReset);
    layout->addWidget(searchBox);

    QGroupBox* classBox = new QGroupBox("Cac Ca Hoc Con Trong - Click vao hang de chon");
    QVBoxLayout* vClass = new QVBoxLayout(classBox);
    availableClassesTable = new QTableWidget();
    availableClassesTable->setColumnCount(7);
    availableClassesTable->setHorizontalHeaderLabels({"Ma Lop", "Mon Hoc", "Lich Hoc", "Hoc Phi (VND)", "Ma GS", "Ten Gia Su", "Trang Thai"});
    availableClassesTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    availableClassesTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    availableClassesTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    availableClassesTable->setWordWrap(true);
    vClass->addWidget(availableClassesTable);
    layout->addWidget(classBox);

    QGroupBox* bookBox = new QGroupBox("Dang Ky Ca Hoc");
    QFormLayout* bookForm = new QFormLayout(bookBox);
    bookForm->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
    bookForm->setFieldGrowthPolicy(QFormLayout::ExpandingFieldsGrow);
    bookForm->setSpacing(10);

    selectedClassIdInput = new QLineEdit();
    selectedClassIdInput->setReadOnly(true);
    selectedClassIdInput->setPlaceholderText("(Click vao hang o bang tren de chon lop)");

    bookingActorLabel = new QLabel();
    bookingActorLabel->setStyleSheet("color:#1e2b4a;font-weight:600;");
    bookingStudentCombo = new QComboBox();
    QWidget* actorBox = new QWidget();
    QHBoxLayout* actorLayout = new QHBoxLayout(actorBox);
    actorLayout->setContentsMargins(0, 0, 0, 0);
    actorLayout->addWidget(bookingActorLabel, 1);
    actorLayout->addWidget(bookingStudentCombo, 1);

    btnBook = new QPushButton("Dang Ky Ca Hoc Nay");
    btnBook->setObjectName("btnSuccess");

    bookForm->addRow("Lop Da Chon:", selectedClassIdInput);
    bookForm->addRow("Hoc Vien:",    actorBox);
    bookForm->addRow("",             btnBook);
    layout->addWidget(bookBox);

    connect(btnSearch, &QPushButton::clicked, this, &MainWindow::onSearchAvailableClasses);
    connect(btnReset,  &QPushButton::clicked, this, &MainWindow::onResetSearchAvailableClasses);
    connect(availableClassesTable, &QTableWidget::cellClicked, this, &MainWindow::onAvailableClassSelected);
    connect(btnBook,   &QPushButton::clicked, this, &MainWindow::onBookClass);

    return tab;
}

QWidget* MainWindow::createTutorTab() {
    QWidget* tab = new QWidget();
    QHBoxLayout* layout = new QHBoxLayout(tab);
    layout->setSpacing(16);
    layout->setContentsMargins(12, 12, 12, 12);

    QWidget* leftPanel = new QWidget();
    QVBoxLayout* leftLayout = new QVBoxLayout(leftPanel);
    leftLayout->setContentsMargins(0, 0, 8, 0);
    leftLayout->setSpacing(12);

    QGroupBox* actorBox = new QGroupBox("Gia Su Dang Thao Tac");
    QHBoxLayout* actorLayout = new QHBoxLayout(actorBox);
    tutorActorLabel = new QLabel();
    tutorActorLabel->setStyleSheet("color:#1e2b4a;font-weight:600;");
    tutorActorCombo = new QComboBox();
    actorLayout->addWidget(tutorActorLabel, 1);
    actorLayout->addWidget(tutorActorCombo, 1);
    leftLayout->addWidget(actorBox);

    QGroupBox* openBox = new QGroupBox("Mo Khung Gio Day Moi");
    QFormLayout* openForm = new QFormLayout(openBox);
    openForm->setLabelAlignment(Qt::AlignRight | Qt::AlignTop);
    openForm->setFieldGrowthPolicy(QFormLayout::ExpandingFieldsGrow);
    openForm->setSpacing(10);

    QLabel* autoIdNote = new QLabel("(He thong tu dong sinh)");
    autoIdNote->setStyleSheet("color:#1e2b4a;font-style:italic;font-weight:600;");

    openSubjectInput = new QLineEdit(); openSubjectInput->setPlaceholderText("Mon hoc (VD: Toan 12)");
    schedulePicker   = new SchedulePicker();
    openFeeInput     = new QLineEdit(); openFeeInput->setPlaceholderText("Hoc phi moi buoi (VD: 140000)");
    openStartDateInput = new QDateEdit(QDate::currentDate());
    openStartDateInput->setDisplayFormat("dd/MM/yyyy");
    openStartDateInput->setCalendarPopup(true);
    openEndDateInput = new QDateEdit(QDate::currentDate().addMonths(3));
    openEndDateInput->setDisplayFormat("dd/MM/yyyy");
    openEndDateInput->setCalendarPopup(true);

    QWidget* dateRow = new QWidget();
    QHBoxLayout* dateLayout = new QHBoxLayout(dateRow);
    dateLayout->setContentsMargins(0, 0, 0, 0);
    dateLayout->setSpacing(6);
    dateLayout->addWidget(openStartDateInput, 1);
    dateLayout->addWidget(new QLabel("den"));
    dateLayout->addWidget(openEndDateInput, 1);

    QPushButton* btnOpen = new QPushButton("Mo Ca Day");
    btnOpen->setObjectName("btnSuccess");

    openForm->addRow("Ma Lop (tu sinh):", autoIdNote);
    openForm->addRow("Mon Hoc:",          openSubjectInput);
    openForm->addRow("Hoc Phi/Buoi:",     openFeeInput);
    openForm->addRow("Thoi Gian Hoc:",    dateRow);
    openForm->addRow("Lich Hoc:",         schedulePicker);
    leftLayout->addWidget(openBox);
    leftLayout->addStretch();

    QScrollArea* scroll = new QScrollArea();
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    scroll->setWidget(leftPanel);

    QWidget* leftColumn = new QWidget();
    QVBoxLayout* leftColumnLayout = new QVBoxLayout(leftColumn);
    leftColumnLayout->setContentsMargins(0, 0, 0, 0);
    leftColumnLayout->setSpacing(8);
    leftColumnLayout->addWidget(scroll, 1);
    leftColumnLayout->addWidget(btnOpen);
    leftColumn->setMinimumWidth(480);
    layout->addWidget(leftColumn, 45);

    QGroupBox* pendingBox = new QGroupBox("Yeu Cau Cho Duyet (PENDING)");
    QVBoxLayout* vPending = new QVBoxLayout(pendingBox);

    pendingRequestsTable = new QTableWidget();
    pendingRequestsTable->setColumnCount(7);
    pendingRequestsTable->setHorizontalHeaderLabels({"Ma Lop", "Mon Hoc", "Lich Hoc", "Ma Hoc Vien", "Ten Hoc Vien", "SDT", "Trang Thai"});
    pendingRequestsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    pendingRequestsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    pendingRequestsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    pendingRequestsTable->setWordWrap(true);
    vPending->addWidget(pendingRequestsTable);

    QHBoxLayout* hActions = new QHBoxLayout();
    hActions->setSpacing(10);
    QPushButton* btnApprove = new QPushButton("Phe Duyet (Kich Hoat Lop && Tao Hop Dong)");
    btnApprove->setObjectName("btnSuccess");
    QPushButton* btnReject  = new QPushButton("Tu Choi (Mo Lai Khung Gio)");
    btnReject->setObjectName("btnDanger");
    hActions->addWidget(btnApprove);
    hActions->addWidget(btnReject);
    vPending->addLayout(hActions);

    layout->addWidget(pendingBox, 55);

    connect(btnOpen,    &QPushButton::clicked, this, &MainWindow::onOpenClass);
    connect(btnApprove, &QPushButton::clicked, this, &MainWindow::onApproveRequest);
    connect(btnReject,  &QPushButton::clicked, this, &MainWindow::onRejectRequest);
    connect(tutorActorCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, [this]() { refreshPendingRequests(); });

    return tab;
}

QWidget* MainWindow::createOverviewTab() {
    QWidget* tab = new QWidget();
    QVBoxLayout* layout = new QVBoxLayout(tab);
    layout->setSpacing(12);
    layout->setContentsMargins(12, 12, 12, 12);

    myClassesBox = new QGroupBox("Lop Hoc Cua Toi");
    QVBoxLayout* vMy = new QVBoxLayout(myClassesBox);

    myClassesTable = new QTableWidget();
    myClassesTable->setColumnCount(7);
    myClassesTable->setHorizontalHeaderLabels({"Ma Lop", "Mon Hoc", "Lich Hoc", "Hoc Phi", "Doi Tac", "Trang Thai", "Ma Hop Dong"});
    myClassesTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    myClassesTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    myClassesTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    myClassesTable->setSelectionMode(QAbstractItemView::SingleSelection);
    myClassesTable->setWordWrap(true);
    vMy->addWidget(myClassesTable);

    QHBoxLayout* hClassActions = new QHBoxLayout();
    btnDeleteClass = new QPushButton("Xoa Lop Trong");
    btnDeleteClass->setObjectName("btnDanger");
    btnCancelBooking = new QPushButton("Rut Dang Ky");
    btnCancelBooking->setObjectName("btnDanger");
    hClassActions->addStretch();
    hClassActions->addWidget(btnDeleteClass);
    hClassActions->addWidget(btnCancelBooking);
    vMy->addLayout(hClassActions);
    layout->addWidget(myClassesBox);

    connect(btnDeleteClass,   &QPushButton::clicked, this, &MainWindow::onDeleteClass);
    connect(btnCancelBooking, &QPushButton::clicked, this, &MainWindow::onCancelBooking);
    connect(myClassesTable, &QTableWidget::itemSelectionChanged, this, &MainWindow::updateClassActions);

    connect(myClassesTable, &QTableWidget::cellClicked, this, [this](int row, int col) {
        if (col != 4 || m_currentRole != "Student") return;
        QTableWidgetItem* item = myClassesTable->item(row, 4);
        if (item) showTutorProfile(item->data(Qt::UserRole).toString());
    });

    contractsBox = new QGroupBox("Hop Dong Cua Toi");
    QVBoxLayout* vCt = new QVBoxLayout(contractsBox);
    contractsTableWidget = new QTableWidget();
    contractsTableWidget->setColumnCount(9);
    contractsTableWidget->setHorizontalHeaderLabels({"Ma Hop Dong", "Ma Hoc Vien", "Ma Gia Su", "Doi Tac", "Mon Hoc",
                                                     "Lich Trinh", "Trang Thai", "Yeu Cau Boi", "Ly Do Ket Thuc"});
    contractsTableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    contractsTableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    contractsTableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    contractsTableWidget->setSelectionMode(QAbstractItemView::SingleSelection);
    contractsTableWidget->setWordWrap(true);
    vCt->addWidget(contractsTableWidget);

    QHBoxLayout* hContractActions = new QHBoxLayout();
    btnRequestEnd = new QPushButton("Yeu Cau Ket Thuc");
    btnRequestEnd->setObjectName("btnDanger");
    btnConfirmEnd = new QPushButton("Dong Y Ket Thuc");
    btnConfirmEnd->setObjectName("btnSuccess");
    btnCancelEnd = new QPushButton("Tu Choi Ket Thuc");
    btnCancelEnd->setObjectName("btnSecondary");
    btnAdminEnd = new QPushButton("Ket Thuc Ngay (Admin)");
    btnAdminEnd->setObjectName("btnDanger");
    hContractActions->addStretch();
    hContractActions->addWidget(btnRequestEnd);
    hContractActions->addWidget(btnConfirmEnd);
    hContractActions->addWidget(btnCancelEnd);
    hContractActions->addWidget(btnAdminEnd);
    vCt->addLayout(hContractActions);
    layout->addWidget(contractsBox);

    connect(btnRequestEnd, &QPushButton::clicked, this, &MainWindow::onRequestEndContract);
    connect(btnConfirmEnd, &QPushButton::clicked, this, &MainWindow::onConfirmEndContract);
    connect(btnCancelEnd,  &QPushButton::clicked, this, &MainWindow::onCancelEndRequest);
    connect(btnAdminEnd,   &QPushButton::clicked, this, &MainWindow::onAdminEndContract);
    connect(contractsTableWidget, &QTableWidget::itemSelectionChanged, this, &MainWindow::updateContractActions);

    connect(contractsTableWidget, &QTableWidget::cellClicked, this, [this](int row, int col) {
        if (m_currentRole == "Student" && col == 3) {
            QTableWidgetItem* item = contractsTableWidget->item(row, 3);
            if (item) {
                QString tutorId = item->data(Qt::UserRole).toString();
                if (!tutorId.isEmpty()) showTutorProfile(tutorId);
            }
        } else if (m_currentRole == "Tutor" && col == 2) {
            QTableWidgetItem* item = contractsTableWidget->item(row, 2);
            if (item) {
                QString studentId = item->data(Qt::UserRole).toString();
                if (!studentId.isEmpty()) showStudentProfile(studentId);
            }
        }
    });

    return tab;
}


void MainWindow::showTutorProfile(const QString& tutorId) {
    Tutor* t = service.tim_gia_su(tutorId.toStdString());
    if (!t) {
        QMessageBox::warning(this, "Canh bao", "Khong tim thay ho so gia su " + tutorId + "!");
        return;
    }

    QDialog dlg(this);
    dlg.setWindowTitle("Ho So Gia Su - " + UiHelper::sang_qstring(t->get_ho_ten()));
    dlg.setMinimumWidth(480);

    QVBoxLayout* root = new QVBoxLayout(&dlg);
    QFormLayout* form = new QFormLayout();
    form->setLabelAlignment(Qt::AlignRight | Qt::AlignTop);
    form->setSpacing(10);

    auto value = [](const QString& text) {
        QLabel* l = new QLabel(text.isEmpty() ? QString("(chua cap nhat)") : text);
        l->setWordWrap(true);
        l->setTextInteractionFlags(Qt::TextSelectableByMouse);
        return l;
    };

    QLabel* name = new QLabel(UiHelper::sang_qstring(t->get_ho_ten()));
    name->setStyleSheet("font-size:16px;font-weight:bold;color:#1e2b4a;");
    form->addRow("Ho va ten:", name);
    form->addRow("Ma gia su:", value(UiHelper::sang_qstring(t->getId())));
    form->addRow("Gioi tinh:", value(UiHelper::sang_qstring(t->get_gioi_tinh())));
    form->addRow("Mon day:", value(UiHelper::sang_qstring(t->get_mon_hoc())));
    form->addRow("Bang cap:", value(UiHelper::sang_qstring(t->get_trinh_do())));
    form->addRow("Kinh nghiem:", value(QString::number(t->get_so_nam_kn()) + " nam"));
    form->addRow("Thanh tich:", value(UiHelper::sang_qstring(t->get_thanh_tich())));
    form->addRow("Lich ranh:", value(UiHelper::sang_qstring(t->getSchedule())));
    root->addLayout(form);

    QDialogButtonBox* buttons = new QDialogButtonBox(QDialogButtonBox::Close);
    connect(buttons, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);
    root->addWidget(buttons);

    dlg.exec();
}

void MainWindow::showStudentProfile(const QString& studentId) {
    Student* s = service.tim_hoc_vien(studentId.toStdString());
    if (!s) {
        QMessageBox::warning(this, "Canh bao", "Khong tim thay ho so hoc vien " + studentId + "!");
        return;
    }

    QDialog dlg(this);
    dlg.setWindowTitle("Ho So Hoc Vien - " + UiHelper::sang_qstring(s->get_ho_ten()));
    dlg.setMinimumWidth(480);

    QVBoxLayout* root = new QVBoxLayout(&dlg);
    QFormLayout* form = new QFormLayout();
    form->setLabelAlignment(Qt::AlignRight | Qt::AlignTop);
    form->setSpacing(10);

    auto value = [](const QString& text) {
        QLabel* l = new QLabel(text.isEmpty() ? QString("(chua cap nhat)") : text);
        l->setWordWrap(true);
        l->setTextInteractionFlags(Qt::TextSelectableByMouse);
        return l;
    };

    QLabel* name = new QLabel(UiHelper::sang_qstring(s->get_ho_ten()));
    name->setStyleSheet("font-size:16px;font-weight:bold;color:#1e2b4a;");
    form->addRow("Ho va ten:", name);
    form->addRow("Ma hoc vien:", value(UiHelper::sang_qstring(s->getId())));
    form->addRow("Gioi tinh:", value(UiHelper::sang_qstring(s->get_gioi_tinh())));
    form->addRow("Ngay sinh:", value(UiHelper::sang_qstring(s->get_ngay_sinh())));
    form->addRow("Khoi lop:", value(UiHelper::sang_qstring(s->get_khoi_lop())));
    form->addRow("So dien thoai:", value(UiHelper::sang_qstring(s->get_sdt())));
    form->addRow("Email:", value(UiHelper::sang_qstring(s->getEmail())));
    form->addRow("Dia chi:", value(UiHelper::sang_qstring(s->get_dia_chi())));
    form->addRow("Mon can hoc:", value(UiHelper::sang_qstring(s->get_mon_hoc())));
    form->addRow("Ngan sach:", value(s->get_ngan_sach() > 0 ? QString::number(s->get_ngan_sach(), 'f', 0) + " VND" : QString()));
    form->addRow("Lich ranh:", value(UiHelper::sang_qstring(s->getSchedule())));
    root->addLayout(form);

    QDialogButtonBox* buttons = new QDialogButtonBox(QDialogButtonBox::Close);
    connect(buttons, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);
    root->addWidget(buttons);

    dlg.exec();
}


QString MainWindow::identityText() const {
    QString info = (m_currentRole == "Guest")
        ? "Dang nhap: Khach (chi xem)"
        : "Xin chao, " + m_currentName + "  |  Vai tro: " + m_currentRole +
          (m_currentPersonId.isEmpty() ? "" : "  |  Ma dinh danh: " + m_currentPersonId);
    return "  " + info + "  ";
}

void MainWindow::refreshIdentity() {
    userInfoLabel->setText(identityText());
    bookingActorLabel->setText(m_currentRole == "Student"
        ? m_currentName + " (" + m_currentPersonId + ")"
        : "Khach - can dang nhap tai khoan Hoc Vien de dang ky");
    tutorActorLabel->setText(m_currentName + " (" + m_currentPersonId + ")");
}


QWidget* MainWindow::createProfileTab() {
    bool isTutor = (m_currentRole == "Tutor");

    QWidget* tab = new QWidget();
    QVBoxLayout* outer = new QVBoxLayout(tab);
    outer->setContentsMargins(12, 12, 12, 12);

    QGroupBox* box = new QGroupBox(isTutor ? "Ho So Gia Su" : "Ho So Hoc Vien");
    QFormLayout* form = new QFormLayout(box);
    form->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
    form->setFieldGrowthPolicy(QFormLayout::ExpandingFieldsGrow);
    form->setSpacing(10);

    pfIdLabel = new QLabel();
    pfIdLabel->setStyleSheet("color:#1e2b4a;font-weight:600;");
    pfName    = new QLineEdit();
    pfPhone   = new QLineEdit(); pfPhone->setMaxLength(10);
    pfEmail   = new QLineEdit();
    pfGender  = new QComboBox(); pfGender->addItems({"Nam", "Nu"});
    pfDob     = new QLineEdit(); pfDob->setPlaceholderText("dd/mm/yyyy (VD: 15/03/2007)");
    pfAddress = new QLineEdit();
    pfSubjects = new QLineEdit(); pfSubjects->setPlaceholderText("VD: Toan, Ly (ngan cach bang dau phay)");
    pfSchedule = new QLineEdit(); pfSchedule->setPlaceholderText("VD: T2, T4, T6 (ghi chu lich ranh)");
    pfGrade = new QLineEdit();
    pfBudget = new QLineEdit(); pfBudget->setPlaceholderText("VD: 100000");
    pfQualification = new QLineEdit(); pfQualification->setPlaceholderText("VD: Dai hoc Su Pham, IELTS 7.5");
    pfExp = new QLineEdit(); pfExp->setPlaceholderText("VD: 3");
    pfAchievements = new QPlainTextEdit();
    pfAchievements->setPlaceholderText("Mo ta thanh tich (giai thuong, chung chi, ket qua hoc sinh...)");
    pfAchievements->setFixedHeight(90);

    form->addRow(isTutor ? "Ma Gia Su:" : "Ma Hoc Vien:", pfIdLabel);
    form->addRow("Ho va Ten:", pfName);
    form->addRow("So DT:",     pfPhone);
    form->addRow("Email:",     pfEmail);
    form->addRow("Gioi tinh:", pfGender);
    form->addRow("Ngay sinh:", pfDob);
    form->addRow("Dia chi:",   pfAddress);
    if (isTutor) {
        form->addRow("Mon day:",         pfSubjects);
        form->addRow("Bang cap:",        pfQualification);
        form->addRow("So nam kinh nghiem:", pfExp);
        form->addRow("Thanh tich:",      pfAchievements);
        form->addRow("Lich ranh:",       pfSchedule);
    } else {
        form->addRow("Lop:",             pfGrade);
        form->addRow("Mon quan tam:",    pfSubjects);
        form->addRow("Hoc phi mong muon:", pfBudget);
        form->addRow("Lich ranh:",       pfSchedule);
    }

    btnSaveProfile = new QPushButton("Luu Ho So");
    btnSaveProfile->setObjectName("btnSuccess");
    btnResetProfile = new QPushButton("Hoan Tac");
    btnResetProfile->setObjectName("btnSecondary");
    QHBoxLayout* buttons = new QHBoxLayout();
    buttons->addWidget(btnSaveProfile);
    buttons->addWidget(btnResetProfile);
    buttons->addStretch();
    form->addRow("", buttons);

    QWidget* notUsed[3] = {nullptr, nullptr, nullptr};
    if (isTutor) { notUsed[0] = pfGrade; notUsed[1] = pfBudget; }
    else         { notUsed[0] = pfQualification; notUsed[1] = pfExp; notUsed[2] = pfAchievements; }
    for (QWidget* w : notUsed) {
        if (w) { w->setParent(tab); w->hide(); }
    }

    QScrollArea* scroll = new QScrollArea();
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    box->setMaximumWidth(760);
    QWidget* holder = new QWidget();
    QHBoxLayout* hl = new QHBoxLayout(holder);
    hl->addWidget(box);
    hl->addStretch();
    scroll->setWidget(holder);
    outer->addWidget(scroll);

    connect(btnSaveProfile,  &QPushButton::clicked, this, &MainWindow::onSaveProfile);
    connect(btnResetProfile, &QPushButton::clicked, this, &MainWindow::loadProfileForm);

    loadProfileForm();
    return tab;
}

void MainWindow::loadProfileForm() {
    bool isTutor = (m_currentRole == "Tutor");
    bool isStudent = (m_currentRole == "Student");
    pfIdLabel->setText(m_currentPersonId);

    bool found = false;
    std::string id = m_currentPersonId.toStdString();
    if (isTutor) {
        Tutor* t = service.tim_gia_su(id);
        if (t) {
            found = true;
            pfName->setText(UiHelper::sang_qstring(t->get_ho_ten()));
            pfPhone->setText(UiHelper::sang_qstring(t->get_sdt()));
            pfEmail->setText(UiHelper::sang_qstring(t->getEmail()));
            pfGender->setCurrentText(t->get_gioi_tinh() == "Nu" ? "Nu" : "Nam");
            pfDob->setText(UiHelper::sang_qstring(t->get_ngay_sinh()));
            pfAddress->setText(UiHelper::sang_qstring(t->get_dia_chi()));
            pfSubjects->setText(UiHelper::sang_qstring(t->get_mon_hoc()));
            pfSchedule->setText(UiHelper::sang_qstring(t->getSchedule()));
            pfQualification->setText(UiHelper::sang_qstring(t->get_trinh_do()));
            pfExp->setText(QString::number(t->get_so_nam_kn()));
            pfAchievements->setPlainText(UiHelper::sang_qstring(t->get_thanh_tich()));
        }
    } else if (isStudent) {
        Student* s = service.tim_hoc_vien(id);
        if (s) {
            found = true;
            pfName->setText(UiHelper::sang_qstring(s->get_ho_ten()));
            pfPhone->setText(UiHelper::sang_qstring(s->get_sdt()));
            pfEmail->setText(UiHelper::sang_qstring(s->getEmail()));
            pfGender->setCurrentText(s->get_gioi_tinh() == "Nu" ? "Nu" : "Nam");
            pfDob->setText(UiHelper::sang_qstring(s->get_ngay_sinh()));
            pfAddress->setText(UiHelper::sang_qstring(s->get_dia_chi()));
            pfSubjects->setText(UiHelper::sang_qstring(s->get_mon_hoc()));
            pfSchedule->setText(UiHelper::sang_qstring(s->getSchedule()));
            pfGrade->setText(UiHelper::sang_qstring(s->get_khoi_lop()));
            pfBudget->setText(QString::number(s->get_ngan_sach(), 'f', 0));
        }
    }
    btnSaveProfile->setEnabled(found);
}

void MainWindow::onSaveProfile() {
    std::string id = m_currentPersonId.toStdString();
    std::string error;
    bool ok = false;

    if (m_currentRole == "Tutor") {
        bool expOk = false;
        int exp = pfExp->text().trimmed().toInt(&expOk);
        if (!expOk) {
            QMessageBox::warning(this, "Canh bao", "So nam kinh nghiem phai la so nguyen (VD: 3)!");
            return;
        }
        TutorProfile p;
        p.ho_ten = pfName->text().trimmed().toStdString();
        p.sdt = pfPhone->text().trimmed().toStdString();
        p.email = pfEmail->text().trimmed().toStdString();
        p.gioi_tinh = pfGender->currentText().toStdString();
        p.ngay_sinh = pfDob->text().trimmed().toStdString();
        p.dia_chi = pfAddress->text().trimmed().toStdString();
        p.mon_hoc = pfSubjects->text().trimmed().toStdString();
        p.schedule = pfSchedule->text().trimmed().toStdString();
        p.trinh_do = pfQualification->text().trimmed().toStdString();
        p.thanh_tich = pfAchievements->toPlainText().trimmed().toStdString();
        p.so_nam_kn = exp;
        ok = service.sua_ho_so_gs(id, p, &error);
    } else if (m_currentRole == "Student") {
        bool budgetOk = true;
        double budget = 0.0;
        QString budgetText = pfBudget->text().trimmed();
        if (!budgetText.isEmpty()) budget = budgetText.toDouble(&budgetOk);
        if (!budgetOk) {
            QMessageBox::warning(this, "Canh bao", "Hoc phi mong muon phai la so (VD: 100000)!");
            return;
        }
        StudentProfile p;
        p.ho_ten = pfName->text().trimmed().toStdString();
        p.sdt = pfPhone->text().trimmed().toStdString();
        p.email = pfEmail->text().trimmed().toStdString();
        p.gioi_tinh = pfGender->currentText().toStdString();
        p.ngay_sinh = pfDob->text().trimmed().toStdString();
        p.dia_chi = pfAddress->text().trimmed().toStdString();
        p.mon_hoc = pfSubjects->text().trimmed().toStdString();
        p.schedule = pfSchedule->text().trimmed().toStdString();
        p.khoi_lop = pfGrade->text().trimmed().toStdString();
        p.ngan_sach = budget;
        ok = service.sua_ho_so_hv(id, p, &error);
    } else {
        return;
    }

    if (!ok) {
        QMessageBox::critical(this, "Loi", "Luu ho so that bai!\n" + UiHelper::sang_qstring(error));
        return;
    }

    if (m_auth && m_auth->tai_khoan_hien_tai()) {
        Account* acc = m_auth->tai_khoan_hien_tai();
        acc->set_ho_ten(pfName->text().trimmed().toStdString());
        acc->set_sdt(pfPhone->text().trimmed().toStdString());
        acc->setEmail(pfEmail->text().trimmed().toStdString());
        m_auth->luu_file();
    }
    m_currentName = pfName->text().trimmed();
    refreshIdentity();
    refreshAllTables();
    QMessageBox::information(this, "Thanh cong", "Da luu ho so!");
}


QString MainWindow::actingStudentId() const {
    if (m_currentRole == "Student") return m_currentPersonId;
    if (m_currentRole == "Admin")   return bookingStudentCombo->currentData().toString();
    return QString();
}

QString MainWindow::actingTutorId() const {
    if (m_currentRole == "Tutor") return m_currentPersonId;
    if (m_currentRole == "Admin") return tutorActorCombo->currentData().toString();
    return QString();
}

void MainWindow::populateActorCombos() {
    if (m_currentRole != "Admin") return;

    QString prevStudent = bookingStudentCombo->currentData().toString();
    QString prevTutor   = tutorActorCombo->currentData().toString();
    QSignalBlocker b1(bookingStudentCombo);
    QSignalBlocker b2(tutorActorCombo);

    bookingStudentCombo->clear();
    Node<Student*>* stCur = service.ds_hoc_vien().getHead();
    while (stCur != nullptr) {
        Student* st = stCur->data;
        bookingStudentCombo->addItem(UiHelper::ten_kem_ma(st->get_ho_ten(), st->getId()),
                                     UiHelper::sang_qstring(st->getId()));
        stCur = stCur->next;
    }
    int si = bookingStudentCombo->findData(prevStudent);
    if (si >= 0) bookingStudentCombo->setCurrentIndex(si);

    tutorActorCombo->clear();
    Node<Tutor*>* tuCur = service.ds_gia_su().getHead();
    while (tuCur != nullptr) {
        Tutor* tu = tuCur->data;
        tutorActorCombo->addItem(UiHelper::ten_kem_ma(tu->get_ho_ten(), tu->getId()),
                                 UiHelper::sang_qstring(tu->getId()));
        tuCur = tuCur->next;
    }
    int ti = tutorActorCombo->findData(prevTutor);
    if (ti >= 0) tutorActorCombo->setCurrentIndex(ti);
}


void MainWindow::onAddStudent() {
    string name     = stNameInput->text().trimmed().toStdString();
    string grade    = stGradeInput->text().trimmed().toStdString();
    string phone    = stPhoneInput->text().trimmed().toStdString();
    string email    = stEmailInput->text().trimmed().toStdString();
    string subjects = stSubjectsInput->text().trimmed().toStdString();
    double budget   = stBudgetInput->text().trimmed().toDouble();

    if (name.empty()) {
        QMessageBox::warning(this, "Canh bao", "Vui long nhap Ho va Ten!");
        return;
    }
    if (!Validator::sdt_hop_le(phone)) {
        QMessageBox::warning(this, "Canh bao", UiHelper::sang_qstring(Validator::loi_sdt(phone)));
        return;
    }
    if (email.empty() || !Validator::email_hop_le(email)) {
        QMessageBox::warning(this, "Canh bao", email.empty() ? "Vui long nhap Email!" : UiHelper::sang_qstring(Validator::loi_email(email)));
        return;
    }

    Student* st = new Student("", name, grade, phone, email, "", "Nam", "", subjects, "", budget);
    if (service.them_hoc_vien(st)) {
        stGeneratedIdLabel->setText(UiHelper::sang_qstring(st->getId()));
        QMessageBox::information(this, "Thanh cong",
            QString("Them hoc vien thanh cong!\nMa tu dong sinh: %1").arg(UiHelper::sang_qstring(st->getId())));
        stNameInput->clear(); stGradeInput->clear(); stPhoneInput->clear();
        stEmailInput->clear(); stSubjectsInput->clear(); stBudgetInput->clear();
        refreshAllTables();
    } else {
        delete st;
        QMessageBox::critical(this, "Loi", "Them hoc vien that bai!");
    }
}

void MainWindow::onAddTutor() {
    string name     = tuNameInput->text().trimmed().toStdString();
    string phone    = tuPhoneInput->text().trimmed().toStdString();
    string email    = tuEmailInput->text().trimmed().toStdString();
    string subjects = tuSubjectsInput->text().trimmed().toStdString();
    int    exp      = tuExpInput->text().trimmed().toInt();

    if (name.empty()) {
        QMessageBox::warning(this, "Canh bao", "Vui long nhap Ho va Ten!");
        return;
    }
    if (!Validator::sdt_hop_le(phone)) {
        QMessageBox::warning(this, "Canh bao", UiHelper::sang_qstring(Validator::loi_sdt(phone)));
        return;
    }
    if (email.empty() || !Validator::email_hop_le(email)) {
        QMessageBox::warning(this, "Canh bao", email.empty() ? "Vui long nhap Email!" : UiHelper::sang_qstring(Validator::loi_email(email)));
        return;
    }

    Tutor* tu = new Tutor("", name, phone, email, "", "Nam", "", subjects, "", exp, 0.0, "");
    if (service.them_gia_su(tu)) {
        tuGeneratedIdLabel->setText(UiHelper::sang_qstring(tu->getId()));
        QMessageBox::information(this, "Thanh cong",
            QString("Them gia su thanh cong!\nMa tu dong sinh: %1").arg(UiHelper::sang_qstring(tu->getId())));
        tuNameInput->clear(); tuPhoneInput->clear(); tuEmailInput->clear();
        tuSubjectsInput->clear(); tuExpInput->clear();
        refreshAllTables();
    } else {
        delete tu;
        QMessageBox::critical(this, "Loi", "Them gia su that bai!");
    }
}

void MainWindow::onSearchAvailableClasses() {
    QString subKey = searchSubjectInput->text().trimmed().toLower();
    availableClassesTable->setRowCount(0);

    int row = 0;

    Node<Class*>* cur = service.ds_lop().getHead();
    while (cur != nullptr) {
        Class* c = cur->data;
        if (c->get_trang_thai() == "AVAILABLE") {
            QString cSub = UiHelper::sang_qstring(c->get_mon_hoc()).toLower();
            if (subKey.isEmpty() || cSub.contains(subKey)) {
                availableClassesTable->insertRow(row);
                availableClassesTable->setItem(row, 0, UiHelper::o_bang(UiHelper::sang_qstring(c->getClassId())));
                availableClassesTable->setItem(row, 1, UiHelper::o_bang(UiHelper::sang_qstring(c->get_mon_hoc())));
                availableClassesTable->setItem(row, 2, UiHelper::o_bang(UiHelper::sang_qstring(c->getSchedule().chuoi_hien_thi())));
                availableClassesTable->setItem(row, 3, UiHelper::o_bang(QString::number(c->get_hoc_phi())));
                availableClassesTable->setItem(row, 4, UiHelper::o_bang(UiHelper::sang_qstring(c->getTutorId())));
                Tutor* t = service.tim_gia_su(c->getTutorId());
                availableClassesTable->setItem(row, 5, UiHelper::o_link_gia_su(t ? UiHelper::sang_qstring(t->get_ho_ten()) : "N/A", c->getTutorId()));
                availableClassesTable->setItem(row, 6, UiHelper::o_bang("AVAILABLE"));
                row++;
            }
        }
        cur = cur->next;
    }
    availableClassesTable->resizeRowsToContents();
}

void MainWindow::onResetSearchAvailableClasses() {
    searchSubjectInput->clear();
    onSearchAvailableClasses();
}

void MainWindow::onAvailableClassSelected(int row, int col) {
    if (row >= 0 && row < availableClassesTable->rowCount()) {
        selectedClassIdInput->setText(availableClassesTable->item(row, 0)->text());
        if (col == 5 && m_currentRole != "Guest") {
            showTutorProfile(availableClassesTable->item(row, 5)->data(Qt::UserRole).toString());
        }
    }
}

void MainWindow::onBookClass() {
    if (m_currentRole == "Guest") {
        QMessageBox::warning(this, "Canh bao", "Che do Khach khong the dang ky. Vui long dang nhap tai khoan Hoc Vien!");
        return;
    }

    string classId   = selectedClassIdInput->text().trimmed().toStdString();
    string studentId = actingStudentId().toStdString();

    if (classId.empty()) {
        QMessageBox::warning(this, "Canh bao", "Vui long chon ca hoc tu danh sach!");
        return;
    }
    if (studentId.empty()) {
        QMessageBox::warning(this, "Canh bao", "Chua co hoc vien de dang ky!");
        return;
    }

    string error;
    if (service.dang_ky_lop(studentId, classId, &error)) {
        QMessageBox::information(this, "Thanh cong",
            QString("Dang ky ca hoc %1 thanh cong!\nCa hoc da chuyen sang PENDING va an khoi hoc vien khac.")
            .arg(UiHelper::sang_qstring(classId)));
        selectedClassIdInput->clear();
        refreshAllTables();
    } else {
        QMessageBox::critical(this, "Loi", "Dang ky that bai!\n" + UiHelper::sang_qstring(error));
        refreshAllTables();
    }
}

void MainWindow::onOpenClass() {
    string tutorId = actingTutorId().toStdString();
    string subject = openSubjectInput->text().trimmed().toStdString();

    if (tutorId.empty()) {
        QMessageBox::warning(this, "Canh bao", "Chua co gia su de mo ca day!");
        return;
    }
    if (subject.empty()) {
        QMessageBox::warning(this, "Canh bao", "Vui long nhap Mon hoc!");
        return;
    }

    bool feeOk = false;
    double fee = openFeeInput->text().trimmed().toDouble(&feeOk);
    if (!feeOk || fee <= 0) {
        QMessageBox::warning(this, "Canh bao", "Hoc phi phai la so lon hon 0 (VD: 140000)!");
        return;
    }

    Schedule schedule;
    QString scheduleError;
    if (!schedulePicker->getSchedule(schedule, &scheduleError)) {
        QMessageBox::warning(this, "Lich hoc chua hop le", scheduleError);
        return;
    }

    QDate startDate = openStartDateInput->date();
    QDate endDate = openEndDateInput->date();
    if (endDate < startDate) {
        QMessageBox::warning(this, "Canh bao", "Ngay ket thuc phai lon hon hoac bang ngay bat dau!");
        return;
    }

    string startStr = startDate.toString("dd/MM/yyyy").toStdString();
    string endStr = endDate.toString("dd/MM/yyyy").toStdString();

    string newClassId, error;
    if (service.mo_lop(tutorId, subject, schedule.chuoi_luu(), fee, startStr, endStr, &newClassId, &error)) {
        QMessageBox::information(this, "Thanh cong",
            QString("Mo ca day thanh cong!\nMa lop tu dong sinh: %1\nThoi gian: %2 -> %3\nLich: %4")
            .arg(UiHelper::sang_qstring(newClassId),
                 UiHelper::sang_qstring(startStr),
                 UiHelper::sang_qstring(endStr),
                 UiHelper::sang_qstring(schedule.chuoi_hien_thi())));
        openSubjectInput->clear();
        openFeeInput->clear();
        openStartDateInput->setDate(QDate::currentDate());
        openEndDateInput->setDate(QDate::currentDate().addMonths(3));
        schedulePicker->reset();
        refreshAllTables();
    } else {
        QMessageBox::critical(this, "Loi", "Mo ca day that bai!\n" + UiHelper::sang_qstring(error));
    }
}

void MainWindow::onApproveRequest() {
    int row = pendingRequestsTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Canh bao", "Vui long chon mot yeu cau tu danh sach!");
        return;
    }

    string classId = pendingRequestsTable->item(row, 0)->text().toStdString();
    string tutorId = actingTutorId().toStdString();
    if (service.duyet_lop(tutorId, classId)) {
        QMessageBox::information(this, "Thanh cong",
            QString("Da phe duyet lop %1 va tao hop dong!").arg(UiHelper::sang_qstring(classId)));
        refreshAllTables();
    } else {
        QMessageBox::critical(this, "Loi", "Phe duyet that bai!");
    }
}

void MainWindow::onRejectRequest() {
    int row = pendingRequestsTable->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Canh bao", "Vui long chon mot yeu cau tu danh sach!");
        return;
    }

    string classId = pendingRequestsTable->item(row, 0)->text().toStdString();
    string tutorId = actingTutorId().toStdString();
    if (service.tu_choi_lop(tutorId, classId)) {
        QMessageBox::information(this, "Thong bao",
            QString("Da tu choi yeu cau lop %1. Khung gio da mo lai.").arg(UiHelper::sang_qstring(classId)));
        refreshAllTables();
    } else {
        QMessageBox::critical(this, "Loi", "Tu choi that bai!");
    }
}


QString MainWindow::selectedCell(QTableWidget* table, int col) {
    int row = table->currentRow();
    if (row < 0 || table->item(row, col) == nullptr) return "";
    return table->item(row, col)->text();
}

bool MainWindow::confirm(const QString& title, const QString& text) {
    return QMessageBox::question(this, title, text, QMessageBox::Yes | QMessageBox::No,
                                 QMessageBox::No) == QMessageBox::Yes;
}

void MainWindow::updateClassActions() {
    QString status = selectedCell(myClassesTable, 5);
    btnDeleteClass->setEnabled(status == "AVAILABLE");
    btnCancelBooking->setEnabled(status == "PENDING");
}

void MainWindow::onDeleteClass() {
    QString classId = selectedCell(myClassesTable, 0);
    if (classId.isEmpty()) return;
    if (!confirm("Xoa lop", "Xoa lop trong " + classId + "?\nThao tac khong the hoan tac.")) return;

    string error;
    if (service.xoa_lop_trong(m_currentPersonId.toStdString(), classId.toStdString(), &error)) {
        QMessageBox::information(this, "Thanh cong", "Da xoa lop " + classId + ".");
        refreshAllTables();
    } else {
        QMessageBox::critical(this, "Loi", UiHelper::sang_qstring(error));
    }
}

void MainWindow::onCancelBooking() {
    QString classId = selectedCell(myClassesTable, 0);
    if (classId.isEmpty()) return;
    if (!confirm("Rut dang ky", "Rut dang ky lop " + classId + "?")) return;

    string error;
    if (service.rut_dang_ky(m_currentPersonId.toStdString(), classId.toStdString(), &error)) {
        QMessageBox::information(this, "Thanh cong", "Da rut dang ky lop " + classId + ".");
        refreshAllTables();
    } else {
        QMessageBox::critical(this, "Loi", UiHelper::sang_qstring(error));
    }
}


void MainWindow::updateContractActions() {
    QString status      = selectedCell(contractsTableWidget, 6);
    QString requestedBy = selectedCell(contractsTableWidget, 7);
    bool isParty = (m_currentRole == "Student" || m_currentRole == "Tutor");
    bool mine    = (requestedBy == m_currentPersonId);

    btnRequestEnd->setEnabled(isParty && status == "Active");
    btnConfirmEnd->setEnabled(isParty && status == "EndRequested" && !mine);
    btnCancelEnd->setEnabled(isParty && status == "EndRequested");
    btnCancelEnd->setText(mine ? "Rut Yeu Cau" : "Tu Choi Ket Thuc");
    btnAdminEnd->setEnabled(status == "Active" || status == "EndRequested");
}

void MainWindow::onRequestEndContract() {
    QString contractId = selectedCell(contractsTableWidget, 0);
    if (contractId.isEmpty()) return;
    bool ok = false;
    QString reason = QInputDialog::getText(this, "Yeu cau ket thuc " + contractId,
                                           "Ly do ket thuc hop dong:", QLineEdit::Normal, "", &ok);
    if (!ok) return;

    string error;
    if (service.yeu_cau_ket_thuc(m_currentPersonId.toStdString(), contractId.toStdString(),
                                   reason.toStdString(), &error)) {
        QMessageBox::information(this, "Da gui yeu cau",
            "Da gui yeu cau ket thuc " + contractId + ". Cho ben con lai xac nhan.");
        refreshAllTables();
    } else {
        QMessageBox::critical(this, "Loi", UiHelper::sang_qstring(error));
    }
}

void MainWindow::onConfirmEndContract() {
    QString contractId = selectedCell(contractsTableWidget, 0);
    if (contractId.isEmpty()) return;
    QString reason = selectedCell(contractsTableWidget, 8);
    if (!confirm("Dong y ket thuc", "Ket thuc hop dong " + contractId + "?\nLy do: " + reason)) return;

    string error;
    if (service.dong_y_ket_thuc(m_currentPersonId.toStdString(), contractId.toStdString(), &error)) {
        QMessageBox::information(this, "Thanh cong", "Hop dong " + contractId + " da ket thuc.");
        refreshAllTables();
    } else {
        QMessageBox::critical(this, "Loi", UiHelper::sang_qstring(error));
    }
}

void MainWindow::onCancelEndRequest() {
    QString contractId = selectedCell(contractsTableWidget, 0);
    if (contractId.isEmpty()) return;

    string error;
    if (service.huy_yeu_cau_ket_thuc(m_currentPersonId.toStdString(), contractId.toStdString(), &error)) {
        QMessageBox::information(this, "Thong bao", "Hop dong " + contractId + " tiep tuc hieu luc.");
        refreshAllTables();
    } else {
        QMessageBox::critical(this, "Loi", UiHelper::sang_qstring(error));
    }
}

void MainWindow::onAdminEndContract() {
    QString contractId = selectedCell(contractsTableWidget, 0);
    if (contractId.isEmpty()) return;
    bool ok = false;
    QString reason = QInputDialog::getText(this, "Ket thuc ngay " + contractId,
                                           "Ly do (co the de trong):", QLineEdit::Normal, "", &ok);
    if (!ok || !confirm("Ket thuc ngay", "Ket thuc ngay hop dong " + contractId +
                                         " ma khong can 2 ben xac nhan?")) return;

    string error;
    if (service.admin_ket_thuc(contractId.toStdString(), reason.toStdString(), &error)) {
        QMessageBox::information(this, "Thanh cong", "Hop dong " + contractId + " da ket thuc.");
        refreshAllTables();
    } else {
        QMessageBox::critical(this, "Loi", UiHelper::sang_qstring(error));
    }
}


void MainWindow::onDeleteStudent() { deletePerson(false); }
void MainWindow::onDeleteTutor()   { deletePerson(true); }

void MainWindow::deletePerson(bool isTutor) {
    if (!m_auth) return;
    QTableWidget* table = isTutor ? tutorTableWidget : studentTableWidget;
    QString id = selectedCell(table, 0);
    QString who = isTutor ? "gia su" : "hoc vien";
    if (id.isEmpty()) {
        QMessageBox::warning(this, "Canh bao", "Vui long chon " + who + " can xoa!");
        return;
    }

    AdminService admin(*m_auth, service);
    string pid = id.toStdString();
    AnhHuongXoa impact = isTutor ? admin.xem_truoc_xoa_gia_su(pid) : admin.xem_truoc_xoa_hoc_vien(pid);
    if (!impact.cho_phep) {
        QMessageBox::warning(this, "Khong the xoa", UiHelper::sang_qstring(impact.ly_do));
        return;
    }

    auto join = [](const vector<string>& v) {
        QStringList list;
        for (const string& s : v) list << UiHelper::sang_qstring(s);
        return list.join(", ");
    };
    QString text = "Xoa " + who + " " + id + " (" + selectedCell(table, 1) + ")?\n";
    if (!impact.lop_bi_xoa.empty())         text += "\n- Xoa lop: " + join(impact.lop_bi_xoa);
    if (!impact.lop_tra_lai.empty())        text += "\n- Tra lai lop cho duyet: " + join(impact.lop_tra_lai);
    if (!impact.tai_khoan_bi_xoa.empty())   text += "\n- Xoa tai khoan: " + join(impact.tai_khoan_bi_xoa);
    if (impact.so_hop_dong_giu_lai > 0)     text += QString("\n- Giu lai %1 hop dong da ket thuc").arg(impact.so_hop_dong_giu_lai);
    text += "\n\nThao tac khong the hoan tac.";
    if (!confirm("Xoa " + who, text)) return;

    string error;
    bool ok = isTutor ? admin.xoa_gia_su(pid, &error) : admin.xoa_hoc_vien(pid, &error);
    if (ok) {
        QMessageBox::information(this, "Thanh cong", "Da xoa " + who + " " + id + ".");
        refreshAllTables();
    } else {
        QMessageBox::critical(this, "Loi", UiHelper::sang_qstring(error));
        refreshAllTables();
    }
}


void MainWindow::refreshPendingRequests() {
    pendingRequestsTable->setRowCount(0);
    string tutorId = actingTutorId().toStdString();
    if (tutorId.empty()) return;

    int row = 0;
    Node<Class*>* cur = service.ds_lop().getHead();
    while (cur != nullptr) {
        Class* c = cur->data;
        if (c->getTutorId() == tutorId && c->get_trang_thai() == "PENDING") {
            Student* s = service.tim_hoc_vien(c->getStudentId());
            pendingRequestsTable->insertRow(row);
            pendingRequestsTable->setItem(row, 0, UiHelper::o_bang(UiHelper::sang_qstring(c->getClassId())));
            pendingRequestsTable->setItem(row, 1, UiHelper::o_bang(UiHelper::sang_qstring(c->get_mon_hoc())));
            pendingRequestsTable->setItem(row, 2, UiHelper::o_bang(UiHelper::sang_qstring(c->getSchedule().chuoi_hien_thi())));
            pendingRequestsTable->setItem(row, 3, UiHelper::o_bang(UiHelper::sang_qstring(c->getStudentId())));
            pendingRequestsTable->setItem(row, 4, UiHelper::o_bang(s ? UiHelper::sang_qstring(s->get_ho_ten()) : "N/A"));
            pendingRequestsTable->setItem(row, 5, UiHelper::o_bang(s ? UiHelper::sang_qstring(s->get_sdt()) : "N/A"));
            pendingRequestsTable->setItem(row, 6, UiHelper::o_bang("PENDING"));
            row++;
        }
        cur = cur->next;
    }
    pendingRequestsTable->resizeRowsToContents();
}

void MainWindow::refreshMyClasses() {
    myClassesTable->setRowCount(0);

    bool isStudent = (m_currentRole == "Student");
    bool isTutor   = (m_currentRole == "Tutor");
    bool isAdmin   = (m_currentRole == "Admin");

    if (isAdmin) {
        myClassesBox->setTitle("Tat Ca Lop Hoc Trong He Thong");
    } else if (isStudent || isTutor) {
        myClassesBox->setTitle("Lop Hoc Cua " + m_currentName + " (" + m_currentPersonId + ")");
    } else {
        myClassesBox->setTitle("Lop Hoc Cua Toi (Can dang nhap de xem)");
        return;
    }

    string me = m_currentPersonId.toStdString();
    int row = 0;
    Node<Class*>* cur = service.ds_lop().getHead();
    while (cur != nullptr) {
        Class* c = cur->data;
        bool match = isAdmin ||
            (isStudent && c->getStudentId() == me && c->get_trang_thai() != "AVAILABLE") ||
            (isTutor   && c->getTutorId()   == me);

        if (match) {
            myClassesTable->insertRow(row);
            myClassesTable->setItem(row, 0, UiHelper::o_bang(UiHelper::sang_qstring(c->getClassId())));
            myClassesTable->setItem(row, 1, UiHelper::o_bang(UiHelper::sang_qstring(c->get_mon_hoc())));
            myClassesTable->setItem(row, 2, UiHelper::o_bang(UiHelper::sang_qstring(c->getSchedule().chuoi_hien_thi())));
            myClassesTable->setItem(row, 3, UiHelper::o_bang(QString::number(c->get_hoc_phi())));

            Tutor* t = service.tim_gia_su(c->getTutorId());
            Student* s = service.tim_hoc_vien(c->getStudentId());
            QString tutorName   = t ? UiHelper::sang_qstring(t->get_ho_ten()) : UiHelper::sang_qstring(c->getTutorId()) + " (da xoa)";
            QString studentName = c->getStudentId().empty() ? QString("(chua co hoc vien)")
                                : (s ? UiHelper::sang_qstring(s->get_ho_ten()) : UiHelper::sang_qstring(c->getStudentId()) + " (da xoa)");

            QString partner;
            if (isStudent)    partner = tutorName;
            else if (isTutor) partner = studentName;
            else              partner = studentName + "  -  " + tutorName;
            myClassesTable->setItem(row, 4, isStudent ? UiHelper::o_link_gia_su(partner, c->getTutorId()) : UiHelper::o_bang(partner));
            myClassesTable->setItem(row, 5, UiHelper::o_bang(UiHelper::sang_qstring(c->get_trang_thai())));
            myClassesTable->setItem(row, 6, UiHelper::o_bang(UiHelper::sang_qstring(c->getContractId())));
            row++;
        }
        cur = cur->next;
    }
    myClassesTable->resizeRowsToContents();
    updateClassActions();
}

void MainWindow::refreshContracts() {
    contractsTableWidget->setRowCount(0);

    bool isStudent = (m_currentRole == "Student");
    bool isTutor   = (m_currentRole == "Tutor");
    bool isAdmin   = (m_currentRole == "Admin");

    contractsBox->setTitle(isAdmin ? "Toan Bo Hop Dong Trong He Thong" : "Hop Dong Cua Toi");
    if (!isAdmin && !isStudent && !isTutor) return;

    if (isStudent) {
        contractsTableWidget->setHorizontalHeaderLabels({"Ma Hop Dong", "Ma Hoc Vien", "Ma Gia Su", "Ten Gia Su", "Mon Hoc",
                                                         "Lich Trinh", "Trang Thai", "Yeu Cau Boi", "Ly Do Ket Thuc"});
    } else if (isTutor) {
        contractsTableWidget->setHorizontalHeaderLabels({"Ma Hop Dong", "Ma Hoc Vien", "Ten Hoc Vien", "Ma Gia Su", "Mon Hoc",
                                                         "Lich Trinh", "Trang Thai", "Yeu Cau Boi", "Ly Do Ket Thuc"});
    } else {
        contractsTableWidget->setHorizontalHeaderLabels({"Ma Hop Dong", "Ma Hoc Vien", "Ma Gia Su", "Doi Tac", "Mon Hoc",
                                                         "Lich Trinh", "Trang Thai", "Yeu Cau Boi", "Ly Do Ket Thuc"});
    }

    string me = m_currentPersonId.toStdString();
    int row = 0;
    Node<Contract*>* cur = service.ds_hop_dong().getHead();
    while (cur != nullptr) {
        Contract* ct = cur->data;
        bool match = isAdmin ||
            (isStudent && ct->getStudentId() == me) ||
            (isTutor   && ct->getTutorId()   == me);

        if (match) {
            Tutor* t = service.tim_gia_su(ct->getTutorId());
            Student* s = service.tim_hoc_vien(ct->getStudentId());
            QString tutorName   = t ? UiHelper::sang_qstring(t->get_ho_ten()) : UiHelper::sang_qstring(ct->getTutorId()) + " (da xoa)";
            QString studentName = s ? UiHelper::sang_qstring(s->get_ho_ten()) : UiHelper::sang_qstring(ct->getStudentId()) + " (da xoa)";

            QString period = (ct->get_ngay_bat_dau().empty() && ct->get_ngay_ket_thuc().empty())
                ? QString("-")
                : UiHelper::sang_qstring(ct->get_ngay_bat_dau()) + " -> " + UiHelper::sang_qstring(ct->get_ngay_ket_thuc());
            contractsTableWidget->insertRow(row);
            contractsTableWidget->setItem(row, 0, UiHelper::o_bang(UiHelper::sang_qstring(ct->getContractId())));
            contractsTableWidget->setItem(row, 1, UiHelper::o_bang(UiHelper::sang_qstring(ct->getStudentId())));
            if (isStudent) {
                contractsTableWidget->setItem(row, 2, UiHelper::o_bang(UiHelper::sang_qstring(ct->getTutorId())));
                contractsTableWidget->setItem(row, 3, t ? UiHelper::o_link_gia_su(tutorName, ct->getTutorId()) : UiHelper::o_bang(tutorName));
            } else if (isTutor) {
                contractsTableWidget->setItem(row, 2, s ? UiHelper::o_link_hoc_vien(studentName, ct->getStudentId()) : UiHelper::o_bang(studentName));
                contractsTableWidget->setItem(row, 3, UiHelper::o_bang(UiHelper::sang_qstring(ct->getTutorId())));
            } else {
                contractsTableWidget->setItem(row, 2, UiHelper::o_bang(UiHelper::sang_qstring(ct->getTutorId())));
                contractsTableWidget->setItem(row, 3, UiHelper::o_bang(studentName + "  -  " + tutorName));
            }
            contractsTableWidget->setItem(row, 4, UiHelper::o_bang(UiHelper::sang_qstring(ct->get_mon_hoc())));
            contractsTableWidget->setItem(row, 5, UiHelper::o_bang(period));
            contractsTableWidget->setItem(row, 6, UiHelper::o_bang(UiHelper::sang_qstring(ct->get_trang_thai())));
            contractsTableWidget->setItem(row, 7, UiHelper::o_bang(UiHelper::sang_qstring(ct->get_nguoi_yeu_cau())));
            QString reason = UiHelper::sang_qstring(ct->get_ly_do_ket_thuc());
            if (!ct->get_ngay_da_ket_thuc().empty()) reason += " (" + UiHelper::sang_qstring(ct->get_ngay_da_ket_thuc()) + ")";
            contractsTableWidget->setItem(row, 8, UiHelper::o_bang(reason));

            if (ct->get_trang_thai() == "EndRequested") {
                for (int col = 0; col < contractsTableWidget->columnCount(); col++)
                    contractsTableWidget->item(row, col)->setBackground(QColor("#fef3c7"));
            }
            row++;
        }
        cur = cur->next;
    }
    contractsTableWidget->resizeRowsToContents();
    updateContractActions();
}

void MainWindow::refreshAllTables() {
    populateActorCombos();

    studentTableWidget->setRowCount(0);
    int sRow = 0;
    Node<Student*>* stCur = service.ds_hoc_vien().getHead();
    while (stCur != nullptr) {
        Student* s = stCur->data;
        studentTableWidget->insertRow(sRow);
        studentTableWidget->setItem(sRow, 0, UiHelper::o_bang(UiHelper::sang_qstring(s->getId())));
        studentTableWidget->setItem(sRow, 1, UiHelper::o_bang(UiHelper::sang_qstring(s->get_ho_ten())));
        studentTableWidget->setItem(sRow, 2, UiHelper::o_bang(UiHelper::sang_qstring(s->get_gioi_tinh())));
        studentTableWidget->setItem(sRow, 3, UiHelper::o_bang(UiHelper::sang_qstring(s->get_ngay_sinh())));
        studentTableWidget->setItem(sRow, 4, UiHelper::o_bang(UiHelper::sang_qstring(s->get_khoi_lop())));
        studentTableWidget->setItem(sRow, 5, UiHelper::o_bang(UiHelper::sang_qstring(s->get_sdt())));
        studentTableWidget->setItem(sRow, 6, UiHelper::o_bang(UiHelper::sang_qstring(s->getEmail())));
        studentTableWidget->setItem(sRow, 7, UiHelper::o_bang(UiHelper::sang_qstring(s->get_dia_chi())));
        studentTableWidget->setItem(sRow, 8, UiHelper::o_bang(UiHelper::sang_qstring(s->get_mon_hoc())));
        studentTableWidget->setItem(sRow, 9, UiHelper::o_bang(QString::number(s->get_ngan_sach(), 'f', 0)));
        sRow++;
        stCur = stCur->next;
    }

    tutorTableWidget->setRowCount(0);
    int tRow = 0;
    Node<Tutor*>* tuCur = service.ds_gia_su().getHead();
    while (tuCur != nullptr) {
        Tutor* t = tuCur->data;
        tutorTableWidget->insertRow(tRow);
        tutorTableWidget->setItem(tRow, 0, UiHelper::o_bang(UiHelper::sang_qstring(t->getId())));
        tutorTableWidget->setItem(tRow, 1, UiHelper::o_bang(UiHelper::sang_qstring(t->get_ho_ten())));
        tutorTableWidget->setItem(tRow, 2, UiHelper::o_bang(UiHelper::sang_qstring(t->get_gioi_tinh())));
        tutorTableWidget->setItem(tRow, 3, UiHelper::o_bang(UiHelper::sang_qstring(t->get_ngay_sinh())));
        tutorTableWidget->setItem(tRow, 4, UiHelper::o_bang(UiHelper::sang_qstring(t->get_sdt())));
        tutorTableWidget->setItem(tRow, 5, UiHelper::o_bang(UiHelper::sang_qstring(t->getEmail())));
        tutorTableWidget->setItem(tRow, 6, UiHelper::o_bang(UiHelper::sang_qstring(t->get_dia_chi())));
        tutorTableWidget->setItem(tRow, 7, UiHelper::o_bang(UiHelper::sang_qstring(t->get_mon_hoc())));
        tutorTableWidget->setItem(tRow, 8, UiHelper::o_bang(UiHelper::sang_qstring(t->get_trinh_do())));
        tutorTableWidget->setItem(tRow, 9, UiHelper::o_bang(QString::number(t->get_so_nam_kn()) + " nam"));
        tutorTableWidget->setItem(tRow, 10, UiHelper::o_bang(UiHelper::sang_qstring(t->get_thanh_tich()).replace('\n', ' ')));
        tRow++;
        tuCur = tuCur->next;
    }

    onSearchAvailableClasses();
    refreshPendingRequests();
    refreshMyClasses();
    refreshContracts();
}

void MainWindow::applyRolePermissions() {
    bool isAdmin = (m_currentRole == "Admin");
    bookingStudentCombo->setVisible(isAdmin);
    bookingActorLabel->setVisible(!isAdmin);
    tutorActorCombo->setVisible(isAdmin);
    tutorActorLabel->setVisible(!isAdmin);
    btnDeleteClass->setVisible(m_currentRole == "Tutor");
    btnCancelBooking->setVisible(m_currentRole == "Student");
    bool isParty = (m_currentRole == "Student" || m_currentRole == "Tutor");
    btnRequestEnd->setVisible(isParty);
    btnConfirmEnd->setVisible(isParty);
    btnCancelEnd->setVisible(isParty);
    btnAdminEnd->setVisible(isAdmin);

    refreshIdentity();

    if (m_currentRole == "Student") {
        tabWidget->removeTab(2);
        tabWidget->removeTab(0);
        tabWidget->setCurrentIndex(0);
    } else if (m_currentRole == "Tutor") {
        tabWidget->removeTab(1);
        tabWidget->removeTab(0);
        tabWidget->setCurrentIndex(0);
    } else if (m_currentRole == "Admin") {
        tabWidget->removeTab(4);
        tabWidget->setCurrentIndex(0);
    } else {
        tabWidget->removeTab(4);
        tabWidget->removeTab(2);
        tabWidget->removeTab(0);
        tabWidget->setCurrentIndex(0);
        btnBook->setEnabled(false);
    }
}

void MainWindow::onLogout() {
    if (!m_auth) {
        close();
        return;
    }
    m_auth->logout();

    this->hide();

    LoginWindow* loginWin = new LoginWindow(*m_auth);
    if (loginWin->exec() == QDialog::Accepted) {
        MainWindow* newMain = new MainWindow(m_auth, service);
        newMain->show();
    }
    delete loginWin;
    this->close();
}
