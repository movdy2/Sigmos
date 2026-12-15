#pragma once
// Native LaTeX preview: a small layout engine on top of QPainter. No web view, no HTML.
// Supported: letters/digits, + - = ( ) [ ] , . / < > |, ^ _ {..}, \frac, \sqrt, \bar, \hat,
// \vec, \text, \mathrm, Greek letters, \times \cdot \pm \leq \geq \neq \approx \infty \circ,
// \sin \cos \tan \log \ln \exp. Anything else is drawn as plain text.
#include <QFont>
#include <QString>
#include <QWidget>

namespace sigmos::ui {

class LatexPreview : public QWidget {
    Q_OBJECT

public:
    explicit LatexPreview(QWidget* parent = nullptr);

    void setLatex(const QString& latex);
    QString latex() const { return latex_; }

    void setPointSize(qreal points);
    void setAlignment(Qt::Alignment alignment);
    /// Compact cards keep the formula preview readable in lists and calculation summaries.
    void setCompact(bool compact);
    void setErrorText(const QString& text);   // shown instead of the formula

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    QString latex_;
    QString errorText_;
    qreal points_ = 18.0;
    Qt::Alignment alignment_ = Qt::AlignCenter;
    bool compact_ = false;
};

} // namespace sigmos::ui
