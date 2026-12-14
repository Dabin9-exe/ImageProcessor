#ifndef IMAGETRANSFORM_H
#define IMAGETRANSFORM_H

#include <QFileInfo>
#include <QImage>
#include <QPixmap>
#include <QRect>
#include <QSize>
#include <QStack>
#include <QString>
#include <QTransform>

class ImageTransform
{
public:
    ImageTransform() = default;

    // 檔案讀寫與路徑管理
    bool loadFromFile(const QString &filePath);
    bool save();
    bool saveAs(const QString &filePath);

    // 狀態查詢
    bool hasImage() const;
    bool hasFilePath() const;
    QString filePath() const;
    QString fileName() const;
    QSize currentSize() const;
    int rotationAngle() const;
    bool canUndo() const;
    bool canRedo() const;
    bool isModified() const;
    QPixmap currentPixmap() const;

    // 幾何轉換與裁切
    void setRotationAngle(int angle);
    void rotateClockwise();
    void rotateCounterClockwise();
    void applyMirror(bool horizontal, bool vertical);
    void flipHorizontal();
    void flipVertical();
    bool crop(const QRect &rect);

    // 歷史紀錄切換
    bool undo();
    bool redo();

private:
    void pushUndoState();
    void resetRotationSession();

    QString m_filePath;
    QImage m_currentImage;
    QImage m_rotationBaseImage;
    bool m_hasRotationBase = false;
    int m_currentAngle = 0;

    QStack<QImage> m_undoStack;
    QStack<QImage> m_redoStack;
    int m_cleanUndoCount = 0;
};

#endif // IMAGETRANSFORM_H