
Q_OBJECT
public:
explicit Canvas(QWidget* parent = nullptr)
    : QWidget(parent),
    m_penColor(Qt::black),
    m_bgColor(Qt::white),
    m_penSize(8),
    m_drawing(false)
{
    setAttribute(Qt::WA_StaticContents, true);
    setMouseTracking(true);
    // Թափանցիկ շերտ՝ վրձնի հարվածները պահելու համար (ֆոնի գույնը վրան ենք կոմպոզիտ անում paintEvent-ում)
    m_layer = QPixmap(size());
    m_layer.fill(Qt::transparent);
}

QSize minimumSizeHint() const override { return {640, 420}; }

public slots:
void setPenColor() {
    QColor c = QColorDialog::getColor(m_penColor, this, "Choose Pen Color");
    if (c.isValid()) m_penColor = c;
}

void setBackgroundColor() {
    QColor c = QColorDialog::getColor(m_bgColor, this, "Choose Background Color");
    if (c.isValid()) {
        m_bgColor = c;
        update(); // ֆոնը կոմպոզիտ է լինում paintEvent-ում
    }
}

void setPenSize(int s) {
    m_penSize = qMax(1, s);
}

void clearAll() {
    m_layer.fill(Qt::transparent);
    update();
}

void savePng() {
    QString path = QFileDialog::getSaveFileName(
        this, "Save as PNG",
        QDir::homePath() + "/painter_" + QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss") + ".png",
        "PNG Images (*.png)");
    if (path.isEmpty()) return;

    // Կոմպոզիտենք՝ ֆոնի գույն + գծագրված շերտ
    QImage out(size(), QImage::Format_ARGB32_Premultiplied);
    out.fill(m_bgColor);
    {
        QPainter p(&out);
        p.drawPixmap(0, 0, m_layer);
    }
    out.save(path, "PNG");
}

protected:
void paintEvent(QPaintEvent*) override {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);

    // Նախ՝ ֆոնի գույն
    p.fillRect(rect(), m_bgColor);
    // Վրան՝ վրձնի հարվածները պահող թափանցիկ շերտը
    p.drawPixmap(0, 0, m_layer);
}

void mousePressEvent(QMouseEvent* e) override {
    if (e->button() == Qt::LeftButton) {
        m_drawing = true;
        m_lastPos = e->pos();
        drawPoint(m_lastPos); // հպման պահին փոքր կետ
    }
}

void mouseMoveEvent(QMouseEvent* e) override {
    if (m_drawing && (e->buttons() & Qt::LeftButton)) {
        drawLineTo(e->pos());
    }
}

void mouseReleaseEvent(QMouseEvent* e) override {
    if (m_drawing && e->button() == Qt::LeftButton) {
        drawLineTo(e->pos());
        m_drawing = false;
    }
}

void resizeEvent(QResizeEvent* ev) override {
    if (ev->size() == ev->oldSize()) return;
    // Փոխենք շերտի չափը՝ պահպանելով արդեն նկարվածը
    QPixmap newLayer(ev->size());
    newLayer.fill(Qt::transparent);
    {
        QPainter p(&newLayer);
        p.drawPixmap(0, 0, m_layer);
    }
    m_layer = newLayer;
    QWidget::resizeEvent(ev);
}

private:
void drawPoint(const QPoint& pt) {
    QPainter p(&m_layer);
    p.setRenderHint(QPainter::Antialiasing, true);
    QPen pen(m_penColor, m_penSize, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
    p.setPen(pen);
    p.drawPoint(pt);
    update(QRect(pt - QPoint(m_penSize, m_penSize), QSize(m_penSize*2, m_penSize*2)));
    m_lastPos = pt;
}

void drawLineTo(const QPoint& pt) {
    QPainter p(&m_layer);
    p.setRenderHint(QPainter::Antialiasing, true);
    QPen pen(m_penColor, m_penSize, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
    p.setPen(pen);
    p.drawLine(m_lastPos, pt);
    // Թարմացնենք միայն այն տարածաշրջանը, որտեղ նկարել ենք
    int rad = m_penSize + 2;
    update(QRect(m_lastPos, pt).normalized().adjusted(-rad, -rad, +rad, +rad));
    m_lastPos = pt;
}

QPixmap m_layer;     // թափանցիկ շերտ՝ վրձնի հարվածները
QColor  m_penColor;
QColor  m_bgColor;
int     m_penSize;
bool    m_drawing;
QPoint  m_lastPos;
};

class PainterWindow : public QWidget {
    Q_OBJECT
public:
    PainterWindow() {
        auto* canvas = new Canvas(this);

        auto* penBtn = new QPushButton("Pen Color");
        auto* bgBtn  = new QPushButton("Background");
        auto* clearBtn = new QPushButton("Clear");
        auto* saveBtn  = new QPushButton("Save PNG…");

        auto* sizeLbl = new QLabel("Pen Size: 8");
        auto* sizeSlider = new QSlider(Qt::Horizontal);
        sizeSlider->setRange(1, 60);
        sizeSlider->setValue(8);

        connect(sizeSlider, &QSlider::valueChanged, canvas, &Canvas::setPenSize);
        connect(sizeSlider, &QSlider::valueChanged, this, [sizeLbl](int v){
            sizeLbl->setText(QString("Pen Size: %1").arg(v));
        });
        connect(penBtn, &QPushButton::clicked, canvas, &Canvas::setPenColor);
        connect(bgBtn,  &QPushButton::clicked, canvas, &Canvas::setBackgroundColor);
        connect(clearBtn, &QPushButton::clicked, canvas, &Canvas::clearAll);
        connect(saveBtn,  &QPushButton::clicked, canvas, &Canvas::savePng);

        auto* controls = new QVBoxLayout;
        controls->addWidget(sizeLbl);
        controls->addWidget(sizeSlider);
        controls->addSpacing(8);
        controls->addWidget(penBtn);
        controls->addWidget(bgBtn);
        controls->addSpacing(8);
        controls->addWidget(clearBtn);
        controls->addWidget(saveBtn);
        controls->addStretch(1);

        auto* root = new QHBoxLayout;
        root->addWidget(canvas, 1);
        auto* panel = new QWidget;
        panel->setLayout(controls);
        panel->setFixedWidth(160);
        root->addWidget(panel);

        setLayout(root);
        setWindowTitle("Mini Painter (Qt)");
        resize(900, 600);
    }
};

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    PainterWindow w;
    w.show();
    return app.exec();
}

#include "main.moc"
