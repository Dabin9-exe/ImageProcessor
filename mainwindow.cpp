#include "mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    applyStudioTheme();
    createActions();
    createCentralWidget();
    createMenus();
    createToolBars();

    updateActionsState();

    setWindowTitle(tr("桌面影像處理器[*]"));
    setWindowModified(false);
    resize(1080, 720);
}

MainWindow::~MainWindow()
{
}

void MainWindow::applyStudioTheme()
{
    setStyleSheet(R"(
        QMainWindow {
            background-color: #18191c;
        }
        QMenuBar {
            background-color: #202226;
            color: #e5e7eb;
            border-bottom: 1px solid #2e3138;
            padding: 3px 6px;
        }
        QMenuBar::item {
            padding: 5px 10px;
            border-radius: 4px;
        }
        QMenuBar::item:selected {
            background-color: #32363f;
        }
        QMenu {
            background-color: #25272c;
            color: #e5e7eb;
            border: 1px solid #383c45;
            padding: 4px;
        }
        QMenu::item {
            padding: 6px 24px 6px 12px;
            border-radius: 4px;
        }
        QMenu::item:selected {
            background-color: #2563eb;
            color: #ffffff;
        }
        QMenu::item:disabled {
            color: #6b7280;
        }
        QToolBar {
            background-color: #202226;
            border-bottom: 1px solid #2e3138;
            spacing: 4px;
            padding: 4px 8px;
        }
        QToolBar::separator {
            background-color: #343842;
            width: 1px;
            margin: 6px 6px;
        }
        QToolButton {
            background-color: transparent;
            color: #e5e7eb;
            border: 1px solid transparent;
            border-radius: 6px;
            padding: 5px 8px;
            font-size: 12px;
        }
        QToolButton:hover {
            background-color: #2e323b;
            border-color: #3d424e;
        }
        QToolButton:pressed {
            background-color: #23262d;
        }
        QToolButton:checked {
            background-color: #1d4ed8;
            border-color: #3b82f6;
            color: #ffffff;
        }
        QToolButton:disabled {
            color: #6b7280;
        }
        QFrame#SidePanel {
            background-color: #202226;
            border-right: 1px solid #2e3138;
        }
        QGroupBox {
            background-color: #26292e;
            border: 1px solid #343842;
            border-radius: 8px;
            margin-top: 14px;
            padding: 12px 10px 10px 10px;
            color: #f3f4f6;
            font-weight: bold;
            font-size: 13px;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            subcontrol-position: top left;
            left: 10px;
            padding: 0 6px;
            color: #93c5fd;
        }
        QLabel {
            color: #d1d5db;
            font-size: 12px;
        }
        QCheckBox {
            color: #e5e7eb;
            spacing: 8px;
            font-size: 13px;
            padding: 2px 0;
        }
        QCheckBox:disabled {
            color: #6b7280;
        }
        QCheckBox::indicator {
            width: 16px;
            height: 16px;
            border-radius: 4px;
            border: 1px solid #4b5563;
            background-color: #18191c;
        }
        QCheckBox::indicator:checked {
            background-color: #2563eb;
            border-color: #3b82f6;
        }
        QPushButton {
            background-color: #2f333c;
            color: #f3f4f6;
            border: 1px solid #3f4451;
            border-radius: 6px;
            padding: 6px 10px;
            font-size: 12px;
        }
        QPushButton:hover {
            background-color: #3a3f4b;
            border-color: #525866;
        }
        QPushButton:pressed {
            background-color: #252830;
        }
        QPushButton:checked {
            background-color: #1d4ed8;
            border-color: #3b82f6;
            color: #ffffff;
        }
        QPushButton:disabled {
            background-color: #222429;
            border-color: #2d3038;
            color: #6b7280;
        }
        QPushButton#PrimaryBtn {
            background-color: #2563eb;
            border-color: #3b82f6;
            color: #ffffff;
            font-weight: bold;
        }
        QPushButton#PrimaryBtn:hover {
            background-color: #1d4ed8;
        }
        QPushButton#PrimaryBtn:disabled {
            background-color: #222429;
            border-color: #2d3038;
            color: #6b7280;
        }
        QPushButton#ConfirmBtn {
            background-color: #059669;
            border-color: #10b981;
            color: #ffffff;
            font-weight: bold;
        }
        QPushButton#ConfirmBtn:hover {
            background-color: #047857;
        }
        QSpinBox {
            background-color: #18191c;
            color: #f3f4f6;
            border: 1px solid #3f4451;
            border-radius: 6px;
            padding: 4px 8px;
            font-size: 13px;
            font-weight: bold;
        }
        QSpinBox:disabled {
            color: #6b7280;
            border-color: #2d3038;
        }
        QStatusBar {
            background-color: #202226;
            color: #9ca3af;
            border-top: 1px solid #2e3138;
        }
    )");
}

QIcon MainWindow::createToolIcon(ToolIconType type) const
{
    auto renderPixmap = [&](const QColor &primary, const QColor &accent) -> QPixmap {
        QPixmap pm(24, 24);
        pm.fill(Qt::transparent);

        QPainter p(&pm);
        p.setRenderHint(QPainter::Antialiasing, true);

        QPen pen(primary, 1.9, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
        QPen accentPen(accent, 1.9, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
        p.setPen(pen);

        switch (type) {
        case ToolIconType::Open: {
            QPainterPath folder;
            folder.moveTo(3, 7);
            folder.lineTo(9, 7);
            folder.lineTo(11, 9);
            folder.lineTo(21, 9);
            folder.lineTo(21, 19);
            folder.lineTo(3, 19);
            folder.closeSubpath();
            p.drawPath(folder);
            p.setPen(accentPen);
            p.drawLine(12, 16, 12, 11);
            p.drawLine(9, 13, 12, 10);
            p.drawLine(15, 13, 12, 10);
            break;
        }
        case ToolIconType::Save: {
            p.drawRoundedRect(QRectF(4, 4, 16, 16), 2.5, 2.5);
            p.drawRect(QRectF(7, 4, 9, 5));
            p.setPen(accentPen);
            p.drawRect(QRectF(7, 13, 10, 7));
            break;
        }
        case ToolIconType::SaveAs: {
            p.drawRoundedRect(QRectF(3, 4, 14, 15), 2.2, 2.2);
            p.drawRect(QRectF(6, 4, 7, 4.5));
            p.setPen(accentPen);
            p.drawLine(18, 13, 18, 20);
            p.drawLine(14.5, 16.5, 21.5, 16.5);
            break;
        }
        case ToolIconType::Exit: {
            p.drawLine(6, 6, 18, 18);
            p.drawLine(18, 6, 6, 18);
            break;
        }
        case ToolIconType::Undo: {
            QPainterPath arc;
            arc.moveTo(6, 10);
            arc.lineTo(14, 10);
            arc.cubicTo(19, 10, 19, 18, 13, 18);
            arc.lineTo(8, 18);
            p.drawPath(arc);
            p.setPen(accentPen);
            p.drawLine(9, 6, 5, 10);
            p.drawLine(9, 14, 5, 10);
            break;
        }
        case ToolIconType::Redo: {
            QPainterPath arc;
            arc.moveTo(18, 10);
            arc.lineTo(10, 10);
            arc.cubicTo(5, 10, 5, 18, 11, 18);
            arc.lineTo(16, 18);
            p.drawPath(arc);
            p.setPen(accentPen);
            p.drawLine(15, 6, 19, 10);
            p.drawLine(15, 14, 19, 10);
            break;
        }
        case ToolIconType::RotateCW: {
            p.drawArc(QRectF(5, 5, 14, 14), 50 * 16, 275 * 16);
            p.setPen(accentPen);
            p.drawLine(18, 5, 18, 10);
            p.drawLine(13, 10, 18, 10);
            break;
        }
        case ToolIconType::RotateCCW: {
            p.drawArc(QRectF(5, 5, 14, 14), 130 * 16, -275 * 16);
            p.setPen(accentPen);
            p.drawLine(6, 5, 6, 10);
            p.drawLine(11, 10, 6, 10);
            break;
        }
        case ToolIconType::FlipH: {
            p.setPen(QPen(accent, 1.6, Qt::DashLine));
            p.drawLine(12, 4, 12, 20);
            p.setPen(pen);
            QPolygonF leftTri;
            leftTri << QPointF(9, 7) << QPointF(4, 12) << QPointF(9, 17);
            p.drawPolygon(leftTri);
            p.setBrush(accent);
            QPolygonF rightTri;
            rightTri << QPointF(15, 7) << QPointF(20, 12) << QPointF(15, 17);
            p.drawPolygon(rightTri);
            break;
        }
        case ToolIconType::FlipV: {
            p.setPen(QPen(accent, 1.6, Qt::DashLine));
            p.drawLine(4, 12, 20, 12);
            p.setPen(pen);
            QPolygonF topTri;
            topTri << QPointF(7, 9) << QPointF(12, 4) << QPointF(17, 9);
            p.drawPolygon(topTri);
            p.setBrush(accent);
            QPolygonF botTri;
            botTri << QPointF(7, 15) << QPointF(12, 20) << QPointF(17, 15);
            p.drawPolygon(botTri);
            break;
        }
        case ToolIconType::Crop: {
            p.drawLine(7, 3, 7, 17);
            p.drawLine(7, 17, 21, 17);
            p.setPen(accentPen);
            p.drawLine(3, 7, 17, 7);
            p.drawLine(17, 7, 17, 21);
            break;
        }
        case ToolIconType::ConfirmCrop: {
            p.setPen(QPen(QColor("#10b981"), 2.4, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
            p.drawLine(5, 12, 10, 17);
            p.drawLine(10, 17, 19, 7);
            break;
        }
        }
        return pm;
    };

    QIcon icon;
    icon.addPixmap(renderPixmap(QColor("#e5e7eb"), QColor("#60a5fa")), QIcon::Normal);
    icon.addPixmap(renderPixmap(QColor("#525866"), QColor("#4b5563")), QIcon::Disabled);
    return icon;
}

void MainWindow::createActions()
{
    openAction = new QAction(createToolIcon(ToolIconType::Open), tr("開啟影像"), this);
    openAction->setShortcut(QKeySequence::Open);
    openAction->setStatusTip(tr("開啟 PNG / JPG / BMP 影像檔案 (Ctrl+O)"));
    connect(openAction, &QAction::triggered, this, &MainWindow::openImage);

    saveAction = new QAction(createToolIcon(ToolIconType::Save), tr("儲存覆蓋"), this);
    saveAction->setShortcut(QKeySequence::Save);
    saveAction->setStatusTip(tr("直接儲存並覆蓋原始檔案 (Ctrl+S)"));
    connect(saveAction, &QAction::triggered, this, &MainWindow::saveImage);

    saveAsAction = new QAction(createToolIcon(ToolIconType::SaveAs), tr("另存新檔"), this);
    saveAsAction->setShortcut(QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_S));
    saveAsAction->setStatusTip(tr("另存為新影像檔案，保留原圖 (Ctrl+Shift+S)"));
    connect(saveAsAction, &QAction::triggered, this, &MainWindow::saveImageAs);

    exitAction = new QAction(createToolIcon(ToolIconType::Exit), tr("離開程式"), this);
    exitAction->setShortcut(QKeySequence::Quit);
    exitAction->setStatusTip(tr("離開桌面影像處理器 (Ctrl+Q)"));
    connect(exitAction, &QAction::triggered, this, &QWidget::close);

    undoAction = new QAction(createToolIcon(ToolIconType::Undo), tr("復原"), this);
    undoAction->setShortcut(QKeySequence::Undo);
    undoAction->setStatusTip(tr("返回上一步操作 (Ctrl+Z)"));
    connect(undoAction, &QAction::triggered, this, &MainWindow::undoImage);

    redoAction = new QAction(createToolIcon(ToolIconType::Redo), tr("重做"), this);
    redoAction->setShortcut(QKeySequence::Redo);
    redoAction->setStatusTip(tr("返回下一步操作 (Ctrl+Y)"));
    connect(redoAction, &QAction::triggered, this, &MainWindow::redoImage);

    rotateRightAction = new QAction(createToolIcon(ToolIconType::RotateCW), tr("順時針 90°"), this);
    rotateRightAction->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_R));
    rotateRightAction->setStatusTip(tr("順時針旋轉 90 度 (Ctrl+R)"));
    connect(rotateRightAction, &QAction::triggered, this, &MainWindow::rotateRight);

    rotateLeftAction = new QAction(createToolIcon(ToolIconType::RotateCCW), tr("逆時針 90°"), this);
    rotateLeftAction->setShortcut(QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_R));
    rotateLeftAction->setStatusTip(tr("逆時針旋轉 90 度 (Ctrl+Shift+R)"));
    connect(rotateLeftAction, &QAction::triggered, this, &MainWindow::rotateLeft);

    flipHorizontalAction = new QAction(createToolIcon(ToolIconType::FlipH), tr("水平翻轉"), this);
    flipHorizontalAction->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_H));
    flipHorizontalAction->setStatusTip(tr("左右鏡像翻轉影像 (Ctrl+H)"));
    connect(flipHorizontalAction, &QAction::triggered, this, &MainWindow::flipHorizontal);

    flipVerticalAction = new QAction(createToolIcon(ToolIconType::FlipV), tr("垂直翻轉"), this);
    flipVerticalAction->setShortcut(QKeySequence(Qt::CTRL | Qt::SHIFT | Qt::Key_H));
    flipVerticalAction->setStatusTip(tr("上下鏡像翻轉影像 (Ctrl+Shift+H)"));
    connect(flipVerticalAction, &QAction::triggered, this, &MainWindow::flipVertical);

    cropAction = new QAction(createToolIcon(ToolIconType::Crop), tr("框選裁切"), this);
    cropAction->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_X));
    cropAction->setCheckable(true);
    cropAction->setStatusTip(tr("開啟 8 控制點裁切框調整範圍 (Ctrl+X)"));
    connect(cropAction, &QAction::toggled, this, &MainWindow::toggleCropMode);

    confirmCropAction = new QAction(createToolIcon(ToolIconType::ConfirmCrop), tr("確認裁切"), this);
    confirmCropAction->setStatusTip(tr("套用目前選取的裁切範圍 (Enter)"));
    confirmCropAction->setVisible(false);
    connect(confirmCropAction, &QAction::triggered, this, &MainWindow::applyCrop);
}

void MainWindow::createCentralWidget()
{
    m_centralContainer = new QWidget(this);
    auto *rootLayout = new QHBoxLayout(m_centralContainer);
    rootLayout->setContentsMargins(0, 0, 0, 0);
    rootLayout->setSpacing(0);

    // ================= 左側控制面板 =================
    m_sidePanel = new QFrame(m_centralContainer);
    m_sidePanel->setObjectName("SidePanel");
    m_sidePanel->setFixedWidth(256);

    auto *sideLayout = new QVBoxLayout(m_sidePanel);
    sideLayout->setContentsMargins(12, 10, 12, 12);
    sideLayout->setSpacing(10);

    // 1. 影像資訊卡片
    auto *infoGroup = new QGroupBox(tr("影像資訊"), m_sidePanel);
    auto *infoLayout = new QVBoxLayout(infoGroup);
    infoLayout->setSpacing(4);
    m_fileInfoLabel = new QLabel(tr("檔案：尚未載入"), infoGroup);
    m_fileInfoLabel->setWordWrap(true);
    m_resolutionLabel = new QLabel(tr("尺寸：— × — px"), infoGroup);
    infoLayout->addWidget(m_fileInfoLabel);
    infoLayout->addWidget(m_resolutionLabel);
    sideLayout->addWidget(infoGroup);

    // 2. 鏡射控制卡片（支援單選／雙向勾選執行，也支援一鍵翻轉）
    auto *mirrorGroup = new QGroupBox(tr("鏡射翻轉 (Mirror)"), m_sidePanel);
    auto *mirrorLayout = new QVBoxLayout(mirrorGroup);
    mirrorLayout->setSpacing(8);

    auto *checkRow = new QHBoxLayout();
    m_hMirrorCheck = new QCheckBox(tr("水平鏡射"), mirrorGroup);
    m_vMirrorCheck = new QCheckBox(tr("垂直鏡射"), mirrorGroup);
    checkRow->addWidget(m_hMirrorCheck);
    checkRow->addWidget(m_vMirrorCheck);
    mirrorLayout->addLayout(checkRow);

    m_applyMirrorBtn = new QPushButton(tr("執行勾選鏡射"), mirrorGroup);
    m_applyMirrorBtn->setObjectName("PrimaryBtn");
    connect(m_applyMirrorBtn, &QPushButton::clicked, this, &MainWindow::applyMirrorSelection);
    mirrorLayout->addWidget(m_applyMirrorBtn);

    auto *quickMirrorRow = new QHBoxLayout();
    m_quickFlipHBtn = new QPushButton(tr("一鍵水平"), mirrorGroup);
    m_quickFlipVBtn = new QPushButton(tr("一鍵垂直"), mirrorGroup);
    connect(m_quickFlipHBtn, &QPushButton::clicked, this, &MainWindow::flipHorizontal);
    connect(m_quickFlipVBtn, &QPushButton::clicked, this, &MainWindow::flipVertical);
    quickMirrorRow->addWidget(m_quickFlipHBtn);
    quickMirrorRow->addWidget(m_quickFlipVBtn);
    mirrorLayout->addLayout(quickMirrorRow);

    sideLayout->addWidget(mirrorGroup);

    // 3. 連續旋轉控制卡片（QDial 旋鈕 + QSpinBox 精準角度 + 90° 快捷鍵）
    auto *rotateGroup = new QGroupBox(tr("角度旋轉 (Rotate)"), m_sidePanel);
    auto *rotateLayout = new QVBoxLayout(rotateGroup);
    rotateLayout->setSpacing(8);

    auto *dialRow = new QHBoxLayout();
    m_rotateDial = new QDial(rotateGroup);
    m_rotateDial->setRange(0, 360);
    m_rotateDial->setWrapping(true);
    m_rotateDial->setNotchesVisible(true);
    m_rotateDial->setNotchTarget(15.0);
    m_rotateDial->setFixedSize(84, 84);
    connect(m_rotateDial, &QDial::valueChanged, this, &MainWindow::onRotationChanged);

    auto *angleCtrlCol = new QVBoxLayout();
    auto *angleHint = new QLabel(tr("旋轉角度 (基準同源)"), rotateGroup);
    m_rotateSpinBox = new QSpinBox(rotateGroup);
    m_rotateSpinBox->setRange(0, 360);
    m_rotateSpinBox->setSingleStep(15);
    m_rotateSpinBox->setSuffix(tr("°"));
    connect(m_rotateSpinBox, QOverload<int>::of(&QSpinBox::valueChanged), this, &MainWindow::onRotationChanged);
    angleCtrlCol->addWidget(angleHint);
    angleCtrlCol->addWidget(m_rotateSpinBox);
    angleCtrlCol->addStretch();

    dialRow->addWidget(m_rotateDial);
    dialRow->addLayout(angleCtrlCol);
    rotateLayout->addLayout(dialRow);

    auto *rotBtnRow = new QHBoxLayout();
    m_rotateCCWBtn = new QPushButton(tr("↺ -90°"), rotateGroup);
    m_rotateResetBtn = new QPushButton(tr("歸零 0°"), rotateGroup);
    m_rotateCWBtn = new QPushButton(tr("↻ +90°"), rotateGroup);
    connect(m_rotateCCWBtn, &QPushButton::clicked, this, &MainWindow::rotateLeft);
    connect(m_rotateResetBtn, &QPushButton::clicked, this, &MainWindow::resetRotation);
    connect(m_rotateCWBtn, &QPushButton::clicked, this, &MainWindow::rotateRight);
    rotBtnRow->addWidget(m_rotateCCWBtn);
    rotBtnRow->addWidget(m_rotateResetBtn);
    rotBtnRow->addWidget(m_rotateCWBtn);
    rotateLayout->addLayout(rotBtnRow);

    sideLayout->addWidget(rotateGroup);

    // 4. 裁切與歷史紀錄卡片
    auto *toolGroup = new QGroupBox(tr("裁切與歷史紀錄"), m_sidePanel);
    auto *toolLayout = new QVBoxLayout(toolGroup);
    toolLayout->setSpacing(8);

    m_cropToggleBtn = new QPushButton(tr("互動框選裁切 (Ctrl+X)"), toolGroup);
    m_cropToggleBtn->setCheckable(true);
    connect(m_cropToggleBtn, &QPushButton::toggled, cropAction, &QAction::setChecked);
    connect(cropAction, &QAction::toggled, m_cropToggleBtn, &QPushButton::setChecked);
    toolLayout->addWidget(m_cropToggleBtn);

    m_cropConfirmBtn = new QPushButton(tr("確認套用裁切 (Enter)"), toolGroup);
    m_cropConfirmBtn->setObjectName("ConfirmBtn");
    m_cropConfirmBtn->setVisible(false);
    connect(m_cropConfirmBtn, &QPushButton::clicked, this, &MainWindow::applyCrop);
    toolLayout->addWidget(m_cropConfirmBtn);

    auto *histRow = new QHBoxLayout();
    m_undoBtn = new QPushButton(tr("復原 (Ctrl+Z)"), toolGroup);
    m_redoBtn = new QPushButton(tr("重做 (Ctrl+Y)"), toolGroup);
    connect(m_undoBtn, &QPushButton::clicked, this, &MainWindow::undoImage);
    connect(m_redoBtn, &QPushButton::clicked, this, &MainWindow::redoImage);
    histRow->addWidget(m_undoBtn);
    histRow->addWidget(m_redoBtn);
    toolLayout->addLayout(histRow);

    sideLayout->addWidget(toolGroup);
    sideLayout->addStretch();

    rootLayout->addWidget(m_sidePanel);

    // ================= 右側影像預覽畫布 =================
    auto *canvasWrapper = new QWidget(m_centralContainer);
    auto *canvasLayout = new QVBoxLayout(canvasWrapper);
    canvasLayout->setContentsMargins(16, 16, 16, 16);

    imageLabel = new QLabel(tr("點擊上方「開啟影像」或按 Ctrl+O 載入圖片\n支援 PNG / JPG / JPEG / BMP 格式"), canvasWrapper);
    imageLabel->setAlignment(Qt::AlignCenter);
    imageLabel->setMinimumSize(1, 1);
    imageLabel->setStyleSheet(
        "QLabel { background-color: #121316; color: #6b7280; font-size: 14px; "
        "border: 1px solid #2e3138; border-radius: 10px; }"
        );

    m_cropOverlay = new QWidget(imageLabel);
    m_cropOverlay->setMouseTracking(true);
    m_cropOverlay->installEventFilter(this);
    m_cropOverlay->hide();

    canvasLayout->addWidget(imageLabel);
    rootLayout->addWidget(canvasWrapper, 1);

    setCentralWidget(m_centralContainer);
}

void MainWindow::createMenus()
{
    fileMenu = menuBar()->addMenu(tr("檔案 (&File)"));
    fileMenu->addAction(openAction);
    fileMenu->addAction(saveAction);
    fileMenu->addAction(saveAsAction);
    fileMenu->addSeparator();
    fileMenu->addAction(exitAction);

    imageMenu = menuBar()->addMenu(tr("影像 (&Image)"));
    imageMenu->addAction(rotateRightAction);
    imageMenu->addAction(rotateLeftAction);
    imageMenu->addSeparator();
    imageMenu->addAction(flipHorizontalAction);
    imageMenu->addAction(flipVerticalAction);
    imageMenu->addSeparator();
    imageMenu->addAction(cropAction);
    imageMenu->addAction(confirmCropAction);

    editMenu = menuBar()->addMenu(tr("編輯 (&Edit)"));
    editMenu->addAction(undoAction);
    editMenu->addAction(redoAction);
}

void MainWindow::createToolBars()
{
    mainToolBar = addToolBar(tr("Main ToolBar"));
    mainToolBar->setMovable(false);
    mainToolBar->setIconSize(QSize(22, 22));
    mainToolBar->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);

    mainToolBar->addAction(openAction);
    mainToolBar->addAction(saveAction);
    mainToolBar->addAction(saveAsAction);
    mainToolBar->addSeparator();
    mainToolBar->addAction(undoAction);
    mainToolBar->addAction(redoAction);
    mainToolBar->addSeparator();
    mainToolBar->addAction(rotateRightAction);
    mainToolBar->addAction(rotateLeftAction);
    mainToolBar->addAction(flipHorizontalAction);
    mainToolBar->addAction(flipVerticalAction);
    mainToolBar->addSeparator();
    mainToolBar->addAction(cropAction);
    mainToolBar->addAction(confirmCropAction);
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);
    updateImageDisplay();
    if (m_cropOverlay && imageLabel) {
        m_cropOverlay->setGeometry(imageLabel->rect());
        m_cropOverlay->update();
    }
}

void MainWindow::keyPressEvent(QKeyEvent *event)
{
    if (cropAction && cropAction->isChecked()) {
        if (event->key() == Qt::Key_Return || event->key() == Qt::Key_Enter) {
            applyCrop();
            return;
        }
        if (event->key() == Qt::Key_Escape) {
            cropAction->setChecked(false);
            statusBar()->showMessage(tr("已取消裁切"), 2000);
            return;
        }
    }
    QMainWindow::keyPressEvent(event);
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    if (maybeSave()) {
        event->accept();
    } else {
        event->ignore();
    }
}

bool MainWindow::maybeSave()
{
    if (!m_transformer.isModified()) {
        return true;
    }

    QMessageBox::StandardButton ret = QMessageBox::warning(
        this,
        tr("未儲存的變更"),
        tr("目前影像已修改但尚未儲存，是否要先儲存變更？"),
        QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel,
        QMessageBox::Save
        );

    if (ret == QMessageBox::Save) {
        return saveImage();
    }
    if (ret == QMessageBox::Cancel) {
        return false;
    }
    return true;
}

QRectF MainWindow::imageDisplayRect() const
{
    if (!m_transformer.hasImage() || !imageLabel) {
        return QRectF();
    }
    QSize dispSize = m_transformer.currentSize().scaled(imageLabel->size(), Qt::KeepAspectRatio);
    double offsetX = (imageLabel->width() - dispSize.width()) / 2.0;
    double offsetY = (imageLabel->height() - dispSize.height()) / 2.0;
    return QRectF(offsetX, offsetY, dispSize.width(), dispSize.height());
}

QRectF MainWindow::cropBoxScreenRect() const
{
    QRectF disp = imageDisplayRect();
    if (disp.isEmpty()) {
        return QRectF();
    }
    return QRectF(
        disp.left() + m_cropNormRect.left() * disp.width(),
        disp.top() + m_cropNormRect.top() * disp.height(),
        m_cropNormRect.width() * disp.width(),
        m_cropNormRect.height() * disp.height()
        );
}

MainWindow::CropDragMode MainWindow::hitTestCropHandle(const QPointF &pos) const
{
    QRectF box = cropBoxScreenRect();
    if (box.isEmpty()) {
        return CropDragMode::None;
    }

    const double r = 10.0;
    auto nearPt = [&](double x, double y) {
        return QRectF(x - r, y - r, r * 2.0, r * 2.0).contains(pos);
    };

    const double cx = box.center().x();
    const double cy = box.center().y();

    if (nearPt(box.left(), box.top())) return CropDragMode::TopLeft;
    if (nearPt(box.right(), box.top())) return CropDragMode::TopRight;
    if (nearPt(box.right(), box.bottom())) return CropDragMode::BottomRight;
    if (nearPt(box.left(), box.bottom())) return CropDragMode::BottomLeft;

    if (nearPt(cx, box.top())) return CropDragMode::Top;
    if (nearPt(box.right(), cy)) return CropDragMode::Right;
    if (nearPt(cx, box.bottom())) return CropDragMode::Bottom;
    if (nearPt(box.left(), cy)) return CropDragMode::Left;

    if (box.contains(pos)) return CropDragMode::Move;

    return CropDragMode::None;
}

void MainWindow::updateCropCursor(CropDragMode mode)
{
    switch (mode) {
    case CropDragMode::TopLeft:
    case CropDragMode::BottomRight:
        m_cropOverlay->setCursor(Qt::SizeFDiagCursor);
        break;
    case CropDragMode::TopRight:
    case CropDragMode::BottomLeft:
        m_cropOverlay->setCursor(Qt::SizeBDiagCursor);
        break;
    case CropDragMode::Top:
    case CropDragMode::Bottom:
        m_cropOverlay->setCursor(Qt::SizeVerCursor);
        break;
    case CropDragMode::Left:
    case CropDragMode::Right:
        m_cropOverlay->setCursor(Qt::SizeHorCursor);
        break;
    case CropDragMode::Move:
        m_cropOverlay->setCursor(Qt::SizeAllCursor);
        break;
    case CropDragMode::None:
        m_cropOverlay->setCursor(Qt::ArrowCursor);
        break;
    }
}

bool MainWindow::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == m_cropOverlay && cropAction && cropAction->isChecked() && m_transformer.hasImage()) {
        if (event->type() == QEvent::Paint) {
            QPainter painter(m_cropOverlay);
            painter.setRenderHint(QPainter::Antialiasing, false);

            QRectF disp = imageDisplayRect();
            QRectF box = cropBoxScreenRect();
            if (disp.isEmpty() || box.isEmpty()) {
                return true;
            }

            QPainterPath outerPath;
            outerPath.addRect(disp);
            QPainterPath innerPath;
            innerPath.addRect(box);
            painter.fillPath(outerPath.subtracted(innerPath), QColor(0, 0, 0, 150));

            painter.setPen(QPen(QColor(255, 255, 255, 115), 1, Qt::DashLine));
            for (int i = 1; i <= 2; ++i) {
                double x = box.left() + box.width() * i / 3.0;
                double y = box.top() + box.height() * i / 3.0;
                painter.drawLine(QPointF(x, box.top()), QPointF(x, box.bottom()));
                painter.drawLine(QPointF(box.left(), y), QPointF(box.right(), y));
            }

            painter.setPen(QPen(QColor("#60a5fa"), 1.5));
            painter.drawRect(box);

            const double hs = 8.0;
            const double cx = box.center().x();
            const double cy = box.center().y();
            const QPointF handles[8] = {
                {box.left(), box.top()},
                {cx, box.top()},
                {box.right(), box.top()},
                {box.right(), cy},
                {box.right(), box.bottom()},
                {cx, box.bottom()},
                {box.left(), box.bottom()},
                {box.left(), cy}
            };

            painter.setBrush(Qt::white);
            painter.setPen(QPen(QColor("#1d4ed8"), 1.2));
            for (const QPointF &pt : handles) {
                painter.drawRect(QRectF(pt.x() - hs / 2.0, pt.y() - hs / 2.0, hs, hs));
            }

            return true;
        }

        if (event->type() == QEvent::MouseButtonPress) {
            auto *mouseEvent = static_cast<QMouseEvent *>(event);
            if (mouseEvent->button() == Qt::LeftButton) {
                m_dragMode = hitTestCropHandle(mouseEvent->position());
                if (m_dragMode != CropDragMode::None) {
                    m_dragStartPos = mouseEvent->position();
                    m_dragStartNormRect = m_cropNormRect;
                }
                return true;
            }
        }

        if (event->type() == QEvent::MouseMove) {
            auto *mouseEvent = static_cast<QMouseEvent *>(event);
            if (m_dragMode == CropDragMode::None) {
                updateCropCursor(hitTestCropHandle(mouseEvent->position()));
                return true;
            }

            QRectF disp = imageDisplayRect();
            if (disp.width() <= 0 || disp.height() <= 0) {
                return true;
            }

            double dx = (mouseEvent->position().x() - m_dragStartPos.x()) / disp.width();
            double dy = (mouseEvent->position().y() - m_dragStartPos.y()) / disp.height();

            double l = m_dragStartNormRect.left();
            double t = m_dragStartNormRect.top();
            double r = m_dragStartNormRect.right();
            double b = m_dragStartNormRect.bottom();

            const double minW = qMin(0.5, 16.0 / disp.width());
            const double minH = qMin(0.5, 16.0 / disp.height());

            if (m_dragMode == CropDragMode::Move) {
                double w = m_dragStartNormRect.width();
                double h = m_dragStartNormRect.height();
                l = qBound(0.0, l + dx, 1.0 - w);
                t = qBound(0.0, t + dy, 1.0 - h);
                m_cropNormRect = QRectF(l, t, w, h);
            } else {
                if (m_dragMode == CropDragMode::Left || m_dragMode == CropDragMode::TopLeft || m_dragMode == CropDragMode::BottomLeft) {
                    l = qBound(0.0, l + dx, r - minW);
                }
                if (m_dragMode == CropDragMode::Right || m_dragMode == CropDragMode::TopRight || m_dragMode == CropDragMode::BottomRight) {
                    r = qBound(l + minW, r + dx, 1.0);
                }
                if (m_dragMode == CropDragMode::Top || m_dragMode == CropDragMode::TopLeft || m_dragMode == CropDragMode::TopRight) {
                    t = qBound(0.0, t + dy, b - minH);
                }
                if (m_dragMode == CropDragMode::Bottom || m_dragMode == CropDragMode::BottomLeft || m_dragMode == CropDragMode::BottomRight) {
                    b = qBound(t + minH, b + dy, 1.0);
                }
                m_cropNormRect = QRectF(QPointF(l, t), QPointF(r, b));
            }

            QSize imgSize = m_transformer.currentSize();
            int previewW = qRound(m_cropNormRect.width() * imgSize.width());
            int previewH = qRound(m_cropNormRect.height() * imgSize.height());
            statusBar()->showMessage(tr("預計裁切尺寸：%1 × %2 px（按 Enter 或連點兩下確認，Esc 取消）")
                                         .arg(previewW)
                                         .arg(previewH));

            m_cropOverlay->update();
            return true;
        }

        if (event->type() == QEvent::MouseButtonRelease) {
            auto *mouseEvent = static_cast<QMouseEvent *>(event);
            if (mouseEvent->button() == Qt::LeftButton) {
                m_dragMode = CropDragMode::None;
                updateCropCursor(hitTestCropHandle(mouseEvent->position()));
                return true;
            }
        }

        if (event->type() == QEvent::MouseButtonDblClick) {
            auto *mouseEvent = static_cast<QMouseEvent *>(event);
            if (mouseEvent->button() == Qt::LeftButton && cropBoxScreenRect().contains(mouseEvent->position())) {
                applyCrop();
                return true;
            }
        }
    }

    return QMainWindow::eventFilter(watched, event);
}

void MainWindow::syncRotationControls(int angle)
{
    int normalized = ((angle % 360) + 360) % 360;
    if (m_rotateDial) {
        QSignalBlocker blocker(m_rotateDial);
        m_rotateDial->setValue(normalized);
    }
    if (m_rotateSpinBox) {
        QSignalBlocker blocker(m_rotateSpinBox);
        m_rotateSpinBox->setValue(normalized);
    }
}

void MainWindow::updateImageDisplay()
{
    if (!m_transformer.hasImage()) {
        return;
    }

    QPixmap pixmap = m_transformer.currentPixmap();
    imageLabel->setPixmap(pixmap.scaled(
        imageLabel->size(),
        Qt::KeepAspectRatio,
        Qt::SmoothTransformation
        ));

    QSize sz = m_transformer.currentSize();
    if (m_resolutionLabel) {
        m_resolutionLabel->setText(tr("尺寸：%1 × %2 px").arg(sz.width()).arg(sz.height()));
    }
}

void MainWindow::updateActionsState()
{
    const bool hasImage = m_transformer.hasImage();
    saveAction->setEnabled(hasImage);
    saveAsAction->setEnabled(hasImage);
    rotateRightAction->setEnabled(hasImage);
    rotateLeftAction->setEnabled(hasImage);
    flipHorizontalAction->setEnabled(hasImage);
    flipVerticalAction->setEnabled(hasImage);
    cropAction->setEnabled(hasImage);
    undoAction->setEnabled(m_transformer.canUndo());
    redoAction->setEnabled(m_transformer.canRedo());

    if (m_hMirrorCheck) m_hMirrorCheck->setEnabled(hasImage);
    if (m_vMirrorCheck) m_vMirrorCheck->setEnabled(hasImage);
    if (m_applyMirrorBtn) m_applyMirrorBtn->setEnabled(hasImage);
    if (m_quickFlipHBtn) m_quickFlipHBtn->setEnabled(hasImage);
    if (m_quickFlipVBtn) m_quickFlipVBtn->setEnabled(hasImage);

    if (m_rotateDial) m_rotateDial->setEnabled(hasImage);
    if (m_rotateSpinBox) m_rotateSpinBox->setEnabled(hasImage);
    if (m_rotateCCWBtn) m_rotateCCWBtn->setEnabled(hasImage);
    if (m_rotateResetBtn) m_rotateResetBtn->setEnabled(hasImage);
    if (m_rotateCWBtn) m_rotateCWBtn->setEnabled(hasImage);

    if (m_cropToggleBtn) m_cropToggleBtn->setEnabled(hasImage);
    if (m_undoBtn) m_undoBtn->setEnabled(m_transformer.canUndo());
    if (m_redoBtn) m_redoBtn->setEnabled(m_transformer.canRedo());

    setWindowModified(m_transformer.isModified());
}

void MainWindow::openImage()
{
    if (cropAction && cropAction->isChecked()) {
        cropAction->setChecked(false);
    }

    if (!maybeSave()) {
        return;
    }

    QString fileName = QFileDialog::getOpenFileName(
        this,
        tr("開啟影像"),
        "",
        tr("Image Files (*.png *.jpg *.jpeg *.bmp)")
        );
    if (fileName.isEmpty()) {
        return;
    }

    if (!m_transformer.loadFromFile(fileName)) {
        QMessageBox::warning(this, tr("錯誤"), tr("無法讀取此檔案或檔案已損毀"));
        return;
    }

    syncRotationControls(0);
    if (m_hMirrorCheck) m_hMirrorCheck->setChecked(false);
    if (m_vMirrorCheck) m_vMirrorCheck->setChecked(false);
    if (m_fileInfoLabel) {
        m_fileInfoLabel->setText(tr("檔案：%1").arg(m_transformer.fileName()));
    }

    setWindowTitle(tr("%1[*] - 桌面影像處理器").arg(m_transformer.fileName()));
    updateImageDisplay();
    updateActionsState();

    QSize sz = m_transformer.currentSize();
    statusBar()->showMessage(tr("已載入：%1 (%2×%3)")
                                 .arg(fileName)
                                 .arg(sz.width())
                                 .arg(sz.height()), 3000);
}

bool MainWindow::saveImage()
{
    if (!m_transformer.hasImage()) {
        return false;
    }
    if (cropAction && cropAction->isChecked()) {
        cropAction->setChecked(false);
    }

    if (!m_transformer.hasFilePath()) {
        return saveImageAs();
    }

    if (!m_transformer.save()) {
        QMessageBox::warning(this, tr("錯誤"), tr("直接儲存失敗（請確認檔案是否為唯讀或被其他程式佔用）"));
        return false;
    }

    setWindowModified(false);
    statusBar()->showMessage(tr("已覆蓋儲存：%1").arg(m_transformer.filePath()), 3000);
    return true;
}

bool MainWindow::saveImageAs()
{
    if (!m_transformer.hasImage()) {
        return false;
    }
    if (cropAction && cropAction->isChecked()) {
        cropAction->setChecked(false);
    }

    QString selectedFilter;
    QString fileName = QFileDialog::getSaveFileName(
        this,
        tr("另存新檔"),
        m_transformer.filePath(),
        tr("PNG (*.png);;JPEG (*.jpg *.jpeg);;BMP (*.bmp)"),
        &selectedFilter
        );
    if (fileName.isEmpty()) {
        return false;
    }

    if (QFileInfo(fileName).suffix().isEmpty()) {
        if (selectedFilter.startsWith(tr("JPEG"))) {
            fileName += ".jpg";
        } else if (selectedFilter.startsWith(tr("BMP"))) {
            fileName += ".bmp";
        } else {
            fileName += ".png";
        }
    }

    if (!m_transformer.saveAs(fileName)) {
        QMessageBox::warning(this, tr("錯誤"), tr("影像另存失敗，請確認路徑或副檔名"));
        return false;
    }

    if (m_fileInfoLabel) {
        m_fileInfoLabel->setText(tr("檔案：%1").arg(m_transformer.fileName()));
    }
    setWindowTitle(tr("%1[*] - 桌面影像處理器").arg(m_transformer.fileName()));
    setWindowModified(false);
    statusBar()->showMessage(tr("已另存新檔至：%1").arg(fileName), 3000);
    return true;
}

void MainWindow::onRotationChanged(int angle)
{
    if (!m_transformer.hasImage()) {
        return;
    }
    if (cropAction && cropAction->isChecked()) {
        cropAction->setChecked(false);
    }

    m_transformer.setRotationAngle(angle);
    syncRotationControls(m_transformer.rotationAngle());
    updateImageDisplay();
    updateActionsState();

    QSize sz = m_transformer.currentSize();
    statusBar()->showMessage(tr("旋轉角度：%1° (%2×%3)")
                                 .arg(m_transformer.rotationAngle())
                                 .arg(sz.width())
                                 .arg(sz.height()), 2000);
}

void MainWindow::rotateRight()
{
    if (!m_transformer.hasImage()) {
        return;
    }
    if (cropAction && cropAction->isChecked()) {
        cropAction->setChecked(false);
    }

    m_transformer.rotateClockwise();
    syncRotationControls(m_transformer.rotationAngle());
    updateImageDisplay();
    updateActionsState();

    QSize sz = m_transformer.currentSize();
    statusBar()->showMessage(tr("已順時針旋轉至 %1° (%2×%3)")
                                 .arg(m_transformer.rotationAngle())
                                 .arg(sz.width())
                                 .arg(sz.height()), 3000);
}

void MainWindow::rotateLeft()
{
    if (!m_transformer.hasImage()) {
        return;
    }
    if (cropAction && cropAction->isChecked()) {
        cropAction->setChecked(false);
    }

    m_transformer.rotateCounterClockwise();
    syncRotationControls(m_transformer.rotationAngle());
    updateImageDisplay();
    updateActionsState();

    QSize sz = m_transformer.currentSize();
    statusBar()->showMessage(tr("已逆時針旋轉至 %1° (%2×%3)")
                                 .arg(m_transformer.rotationAngle())
                                 .arg(sz.width())
                                 .arg(sz.height()), 3000);
}

void MainWindow::resetRotation()
{
    if (!m_transformer.hasImage()) {
        return;
    }
    onRotationChanged(0);
}

void MainWindow::applyMirrorSelection()
{
    if (!m_transformer.hasImage()) {
        return;
    }
    bool h = m_hMirrorCheck && m_hMirrorCheck->isChecked();
    bool v = m_vMirrorCheck && m_vMirrorCheck->isChecked();
    if (!h && !v) {
        statusBar()->showMessage(tr("請先勾選「水平鏡射」或「垂直鏡射」"), 2500);
        return;
    }
    if (cropAction && cropAction->isChecked()) {
        cropAction->setChecked(false);
    }

    m_transformer.applyMirror(h, v);
    syncRotationControls(0);
    updateImageDisplay();
    updateActionsState();

    QSize sz = m_transformer.currentSize();
    statusBar()->showMessage(tr("已執行鏡射翻轉 (%1×%2)").arg(sz.width()).arg(sz.height()), 3000);
}

void MainWindow::flipHorizontal()
{
    if (!m_transformer.hasImage()) {
        return;
    }
    if (cropAction && cropAction->isChecked()) {
        cropAction->setChecked(false);
    }

    m_transformer.flipHorizontal();
    syncRotationControls(0);
    updateImageDisplay();
    updateActionsState();

    QSize sz = m_transformer.currentSize();
    statusBar()->showMessage(tr("已水平翻轉 (%1×%2)").arg(sz.width()).arg(sz.height()), 3000);
}

void MainWindow::flipVertical()
{
    if (!m_transformer.hasImage()) {
        return;
    }
    if (cropAction && cropAction->isChecked()) {
        cropAction->setChecked(false);
    }

    m_transformer.flipVertical();
    syncRotationControls(0);
    updateImageDisplay();
    updateActionsState();

    QSize sz = m_transformer.currentSize();
    statusBar()->showMessage(tr("已垂直翻轉 (%1×%2)").arg(sz.width()).arg(sz.height()), 3000);
}

void MainWindow::toggleCropMode(bool checked)
{
    if (checked) {
        if (!m_transformer.hasImage()) {
            cropAction->setChecked(false);
            return;
        }
        m_cropNormRect = QRectF(0.0, 0.0, 1.0, 1.0);
        m_dragMode = CropDragMode::None;

        m_cropOverlay->setGeometry(imageLabel->rect());
        m_cropOverlay->show();
        m_cropOverlay->raise();
        m_cropOverlay->update();

        confirmCropAction->setVisible(true);
        if (m_cropConfirmBtn) {
            m_cropConfirmBtn->setVisible(true);
        }
        statusBar()->showMessage(tr("裁切模式：拖曳控制點調整大小、拖曳框內移動｜按 Enter 確認、Esc 取消"));
    } else {
        m_dragMode = CropDragMode::None;
        confirmCropAction->setVisible(false);
        if (m_cropConfirmBtn) {
            m_cropConfirmBtn->setVisible(false);
        }
        if (m_cropOverlay) {
            m_cropOverlay->hide();
        }
        statusBar()->clearMessage();
    }
}

void MainWindow::applyCrop()
{
    if (!cropAction || !cropAction->isChecked() || !m_transformer.hasImage()) {
        return;
    }

    QSize imgSize = m_transformer.currentSize();
    int x = qRound(m_cropNormRect.left() * imgSize.width());
    int y = qRound(m_cropNormRect.top() * imgSize.height());
    int w = qRound(m_cropNormRect.width() * imgSize.width());
    int h = qRound(m_cropNormRect.height() * imgSize.height());

    if (!m_transformer.crop(QRect(x, y, w, h))) {
        QMessageBox::warning(this, tr("提示"), tr("裁切範圍過小"));
        return;
    }

    cropAction->setChecked(false);
    syncRotationControls(0);
    updateImageDisplay();
    updateActionsState();

    QSize sz = m_transformer.currentSize();
    statusBar()->showMessage(tr("已完成裁切：%1×%2").arg(sz.width()).arg(sz.height()), 3000);
}

void MainWindow::undoImage()
{
    if (cropAction && cropAction->isChecked()) {
        cropAction->setChecked(false);
    }
    if (!m_transformer.undo()) {
        return;
    }

    syncRotationControls(0);
    updateImageDisplay();
    updateActionsState();

    QSize sz = m_transformer.currentSize();
    statusBar()->showMessage(tr("已返回上一步 (%1×%2)").arg(sz.width()).arg(sz.height()), 3000);
}

void MainWindow::redoImage()
{
    if (cropAction && cropAction->isChecked()) {
        cropAction->setChecked(false);
    }
    if (!m_transformer.redo()) {
        return;
    }

    syncRotationControls(0);
    updateImageDisplay();
    updateActionsState();

    QSize sz = m_transformer.currentSize();
    statusBar()->showMessage(tr("已返回下一步 (%1×%2)").arg(sz.width()).arg(sz.height()), 3000);
}