#include "imagetransform.h"

bool ImageTransform::loadFromFile(const QString &filePath)
{
    QImage loadedImage(filePath);
    if (loadedImage.isNull()) {
        return false;
    }

    m_filePath = filePath;
    m_currentImage = loadedImage;
    m_undoStack.clear();
    m_redoStack.clear();
    m_cleanUndoCount = 0;
    resetRotationSession();
    return true;
}

bool ImageTransform::save()
{
    if (!hasImage() || m_filePath.isEmpty()) {
        return false;
    }
    if (!m_currentImage.save(m_filePath)) {
        return false;
    }

    m_cleanUndoCount = m_undoStack.size();
    return true;
}

bool ImageTransform::saveAs(const QString &filePath)
{
    if (!hasImage() || filePath.isEmpty()) {
        return false;
    }
    if (!m_currentImage.save(filePath)) {
        return false;
    }

    m_filePath = filePath;
    m_cleanUndoCount = m_undoStack.size();
    return true;
}

bool ImageTransform::hasImage() const
{
    return !m_currentImage.isNull();
}

bool ImageTransform::hasFilePath() const
{
    return !m_filePath.isEmpty();
}

QString ImageTransform::filePath() const
{
    return m_filePath;
}

QString ImageTransform::fileName() const
{
    return QFileInfo(m_filePath).fileName();
}

QSize ImageTransform::currentSize() const
{
    return m_currentImage.size();
}

int ImageTransform::rotationAngle() const
{
    return m_currentAngle;
}

bool ImageTransform::canUndo() const
{
    return hasImage() && !m_undoStack.isEmpty();
}

bool ImageTransform::canRedo() const
{
    return hasImage() && !m_redoStack.isEmpty();
}

bool ImageTransform::isModified() const
{
    return hasImage() && (m_undoStack.size() != m_cleanUndoCount);
}

QPixmap ImageTransform::currentPixmap() const
{
    if (!hasImage()) {
        return QPixmap();
    }
    return QPixmap::fromImage(m_currentImage);
}

void ImageTransform::pushUndoState()
{
    if (m_undoStack.size() < m_cleanUndoCount) {
        m_cleanUndoCount = -1;
    }
    m_undoStack.push(m_currentImage);
    m_redoStack.clear();
}

void ImageTransform::resetRotationSession()
{
    m_rotationBaseImage = QImage();
    m_hasRotationBase = false;
    m_currentAngle = 0;
}

void ImageTransform::setRotationAngle(int angle)
{
    if (!hasImage()) {
        return;
    }

    int normalized = ((angle % 360) + 360) % 360;
    if (!m_hasRotationBase) {
        if (normalized == 0) {
            m_currentAngle = 0;
            return;
        }
        m_rotationBaseImage = m_currentImage;
        pushUndoState();
        m_hasRotationBase = true;
    }

    m_currentAngle = normalized;
    if (normalized == 0) {
        m_currentImage = m_rotationBaseImage;
    } else {
        QTransform transform;
        transform.rotate(static_cast<qreal>(normalized));
        m_currentImage = m_rotationBaseImage.transformed(transform, Qt::SmoothTransformation);
    }
}

void ImageTransform::rotateClockwise()
{
    if (!hasImage()) {
        return;
    }
    setRotationAngle((m_currentAngle + 90) % 360);
}

void ImageTransform::rotateCounterClockwise()
{
    if (!hasImage()) {
        return;
    }
    setRotationAngle((m_currentAngle + 270) % 360);
}

void ImageTransform::applyMirror(bool horizontal, bool vertical)
{
    if (!hasImage() || (!horizontal && !vertical)) {
        return;
    }

    resetRotationSession();
    pushUndoState();

    Qt::Orientations orientations;
    if (horizontal) {
        orientations |= Qt::Horizontal;
    }
    if (vertical) {
        orientations |= Qt::Vertical;
    }
    m_currentImage = m_currentImage.flipped(orientations);
}

void ImageTransform::flipHorizontal()
{
    applyMirror(true, false);
}

void ImageTransform::flipVertical()
{
    applyMirror(false, true);
}

bool ImageTransform::crop(const QRect &rect)
{
    if (!hasImage()) {
        return false;
    }

    QRect validRect = rect.intersected(m_currentImage.rect());
    if (validRect.width() < 2 || validRect.height() < 2) {
        return false;
    }

    resetRotationSession();
    pushUndoState();
    m_currentImage = m_currentImage.copy(validRect);
    return true;
}

bool ImageTransform::undo()
{
    if (!canUndo()) {
        return false;
    }

    resetRotationSession();
    m_redoStack.push(m_currentImage);
    m_currentImage = m_undoStack.pop();
    return true;
}

bool ImageTransform::redo()
{
    if (!canRedo()) {
        return false;
    }

    resetRotationSession();
    m_undoStack.push(m_currentImage);
    m_currentImage = m_redoStack.pop();
    return true;
}