#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "imagetransform.h"

#include <QMainWindow>
#include <QLabel>
#include <QAction>
#include <QMenu>
#include <QMenuBar>
#include <QToolBar>
#include <QGroupBox>
#include <QCheckBox>
#include <QPushButton>
#include <QDial>
#include <QSpinBox>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QFrame>
#include <QIcon>
#include <QApplication>
#include <QFileDialog>
#include <QFileInfo>
#include <QMessageBox>
#include <QStatusBar>
#include <QPixmap>
#include <QResizeEvent>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QCloseEvent>
#include <QPainter>
#include <QPainterPath>
#include <QSignalBlocker>
#include <QPointF>
#include <QRect>
#include <QRectF>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void resizeEvent(QResizeEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void closeEvent(QCloseEvent *event) override;
    bool eventFilter(QObject *watched, QEvent *event) override;

private slots:
    void openImage();
    bool saveImage();
    bool saveImageAs();
    void rotateRight();
    void rotateLeft();
    void resetRotation();
    void onRotationChanged(int angle);
    void flipHorizontal();
    void flipVertical();
    void applyMirrorSelection();
    void toggleCropMode(bool checked);
    void applyCrop();
    void undoImage();
    void redoImage();

private:
    enum class ToolIconType {
        Open,
        Save,
        SaveAs,
        Exit,
        Undo,
        Redo,
        RotateCW,
        RotateCCW,
        FlipH,
        FlipV,
        Crop,
        ConfirmCrop
    };

    enum class CropDragMode {
        None,
        Move,
        TopLeft,
        Top,
        TopRight,
        Right,
        BottomRight,
        Bottom,
        BottomLeft,
        Left
    };

    void applyStudioTheme();
    QIcon createToolIcon(ToolIconType type) const;

    void createActions();
    void createCentralWidget();
    void createMenus();
    void createToolBars();

    void updateImageDisplay();
    void updateActionsState();
    void syncRotationControls(int angle);
    bool maybeSave();

    QRectF imageDisplayRect() const;
    QRectF cropBoxScreenRect() const;
    CropDragMode hitTestCropHandle(const QPointF &pos) const;
    void updateCropCursor(CropDragMode mode);

    // 版面與控制元件
    QWidget *m_centralContainer = nullptr;
    QFrame *m_sidePanel = nullptr;
    QLabel *m_fileInfoLabel = nullptr;
    QLabel *m_resolutionLabel = nullptr;

    QCheckBox *m_hMirrorCheck = nullptr;
    QCheckBox *m_vMirrorCheck = nullptr;
    QPushButton *m_applyMirrorBtn = nullptr;
    QPushButton *m_quickFlipHBtn = nullptr;
    QPushButton *m_quickFlipVBtn = nullptr;

    QDial *m_rotateDial = nullptr;
    QSpinBox *m_rotateSpinBox = nullptr;
    QPushButton *m_rotateCCWBtn = nullptr;
    QPushButton *m_rotateResetBtn = nullptr;
    QPushButton *m_rotateCWBtn = nullptr;

    QPushButton *m_cropToggleBtn = nullptr;
    QPushButton *m_cropConfirmBtn = nullptr;
    QPushButton *m_undoBtn = nullptr;
    QPushButton *m_redoBtn = nullptr;

    QLabel *imageLabel = nullptr;
    QWidget *m_cropOverlay = nullptr;

    // 選單與工具列 QAction
    QAction *openAction = nullptr;
    QAction *saveAction = nullptr;
    QAction *saveAsAction = nullptr;
    QAction *exitAction = nullptr;
    QAction *rotateRightAction = nullptr;
    QAction *rotateLeftAction = nullptr;
    QAction *flipHorizontalAction = nullptr;
    QAction *flipVerticalAction = nullptr;
    QAction *cropAction = nullptr;
    QAction *confirmCropAction = nullptr;
    QAction *undoAction = nullptr;
    QAction *redoAction = nullptr;

    QMenu *fileMenu = nullptr;
    QMenu *imageMenu = nullptr;
    QMenu *editMenu = nullptr;

    QToolBar *mainToolBar = nullptr;

    ImageTransform m_transformer;

    QRectF m_cropNormRect;
    QRectF m_dragStartNormRect;
    QPointF m_dragStartPos;
    CropDragMode m_dragMode = CropDragMode::None;
};

#endif // MAINWINDOW_H