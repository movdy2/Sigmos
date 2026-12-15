#include "DesignPreview.h"

#include "I18n.h"
#include "UiSupport.h"

#include "ui_MainShell.h"
#include "ui_OneSampleEdited.h"
#include "ui_OneSampleInputError.h"
#include "ui_OneSampleReady.h"
#include "ui_OneSampleTTest.h"
#include "ui_StyleGuide.h"
#include "ui_TwoSampleTTest.h"

#include <QComboBox>
#include <QCoreApplication>
#include <QDir>
#include <QFileInfo>
#include <QFont>
#include <QFontDatabase>
#include <QHBoxLayout>
#include <QLabel>
#include <QPixmap>
#include <QRegularExpression>
#include <QScrollArea>
#include <QVBoxLayout>

#include <iostream>

namespace sigmos::ui {

namespace {

/// One entry per converted form: the label the selector shows, the root the form builds and its size.
struct Screen {
    const char* label;
    const char* root;
    int width;
    int height;
    QWidget* (*build)();
};

template <typename Form>
QWidget* buildForm() {
    auto* page = new QWidget;
    auto* ui = new Form;
    ui->setupUi(page);
    // The export spaced 32 labels with `font.letterSpacing`, which no stylesheet can express: the
    // value travels in the form as a dynamic property and is applied here, in pixels, as Qt Quick
    // meant it. A stylesheet that names a family or a size overrides the rest of the font, not this.
    for (QLabel* label : page->findChildren<QLabel*>()) {
        const QVariant spacing = label->property("letterspacing");
        if (!spacing.isValid()) {
            continue;
        }
        QFont font = label->font();
        font.setLetterSpacing(QFont::AbsoluteSpacing, spacing.toDouble());
        label->setFont(font);
    }
    // The form is thrown away with the page, so its Ui object has to be destroyed with it.
    QObject::connect(page, &QObject::destroyed, page, [ui] { delete ui; });
    return page;
}

/// The fonts the designs were drawn in travel in the resource bundle with the images.
void loadDesignFonts() {
    for (const char* font : {":/design/fonts/inter-regular.ttf", ":/design/fonts/inter-semibold.ttf",
                             ":/design/fonts/jetbrainsmono-regular.ttf",
                             ":/design/fonts/jetbrainsmono-medium.ttf"}) {
        QFontDatabase::addApplicationFont(QString::fromLatin1(font));
    }
}

const Screen kScreens[] = {
    {"Desktop assistant", "MainShell", 1280, 800, &buildForm<Ui::MainShell>},
    {"Component style guide", "StyleGuide", 1280, 1213, &buildForm<Ui::StyleGuide>},
    {"One-sample t-test", "OneSampleTTest", 1280, 800, &buildForm<Ui::OneSampleTTest>},
    {"Two-sample t-test", "TwoSampleTTest", 1280, 800, &buildForm<Ui::TwoSampleTTest>},
    {"One-sample, ready", "OneSampleReady", 1280, 800, &buildForm<Ui::OneSampleReady>},
    {"One-sample, edited", "OneSampleEdited", 1280, 800, &buildForm<Ui::OneSampleEdited>},
    {"One-sample, input error", "OneSampleInputError", 1280, 800, &buildForm<Ui::OneSampleInputError>},
};

} // namespace

QStringList DesignPreview::screenNames() {
    QStringList names;
    for (const Screen& screen : kScreens) {
        names << QString::fromLatin1(screen.label);
    }
    return names;
}

int DesignPreview::checkAllForms() {
    loadDesignFonts();
    int failures = 0;
    for (const Screen& screen : kScreens) {
        QWidget* page = screen.build();
        const int widgets = static_cast<int>(page->findChildren<QWidget*>().size());
        const bool built = page->objectName() == QLatin1String(screen.root)
                           && page->width() == screen.width && page->height() == screen.height
                           && widgets > 0;
        std::cout << (built ? "design form ok: " : "design form broken: ") << screen.root << ' '
                  << page->width() << 'x' << page->height() << " with " << widgets << " widgets\n";
        if (!built) {
            ++failures;
        }
        // QSS image URLs can exist in the bundle yet fail to decode (notably without qsvg).
        // Check every painted asset of every screen, not merely whether its form was constructed.
        const QRegularExpression imageUrl(QStringLiteral("url\\((:/design/[^)]+)\\)"));
        auto paintedWidgets = page->findChildren<QWidget*>();
        paintedWidgets.prepend(page);
        int images = 0;
        for (QWidget* widget : paintedWidgets) {
            auto matches = imageUrl.globalMatch(widget->styleSheet());
            while (matches.hasNext()) {
                const QString path = matches.next().captured(1);
                ++images;
                if (QPixmap(path).isNull()) {
                    std::cerr << "design form missing image: " << screen.root << ' '
                              << path.toStdString() << '\n';
                    ++failures;
                }
            }
        }
        if (images == 0) {
            std::cerr << "design form has no painted assets: " << screen.root << '\n';
            ++failures;
        }
        delete page;
    }
    // The dialog is the only part of the design that is interface rather than reference, so its Arabic
    // path is checked too: a missing table entry would leave the English title in an Arabic window.
    DesignPreview arabic(sigmos::Language::Arabic);
    const bool titled = arabic.windowTitle() == localized("Design preview", sigmos::Language::Arabic);
    std::cout << (titled ? "design form ok: Arabic dialog" : "design form broken: Arabic dialog")
              << '\n';
    if (!titled) {
        ++failures;
    }
    return failures == 0 ? 0 : 1;
}

bool DesignPreview::captureForms(const QString& directory) {
    QDir folder;
    if (!folder.mkpath(directory)) {
        std::cerr << "sigmos screenshots: cannot create " << directory.toStdString() << '\n';
        return false;
    }
    folder = QDir(directory);
    loadDesignFonts();
    bool ok = true;
    int written = 0;
    for (const Screen& screen : kScreens) {
        QWidget* page = screen.build();
        page->ensurePolished();
        QCoreApplication::processEvents();
        const QString path =
            folder.filePath(QStringLiteral("design_%1.png").arg(QString::fromLatin1(screen.root)));
        if (page->grab().save(path, "PNG")) {
            ++written;
        } else {
            std::cerr << "sigmos screenshots: cannot write " << path.toStdString() << '\n';
            ok = false;
        }
        delete page;
    }
    if (ok) {
        std::cout << "sigmos screenshots: " << written << " design screens written to "
                  << directory.toStdString() << '\n';
    }
    return ok;
}

bool DesignPreview::compareForms(const QString& directory) {
    loadDesignFonts();
    bool ok = true;
    int compared = 0;
    for (const Screen& screen : kScreens) {
        const QString name = QStringLiteral("design_%1.png").arg(QString::fromLatin1(screen.root));
        const QImage baseline = QImage(QDir(directory).filePath(name)).convertToFormat(QImage::Format_RGB32);
        if (baseline.isNull()) {
            std::cerr << "sigmos design screenshots: no baseline for " << name.toStdString() << '\n';
            ok = false;
            continue;
        }
        QWidget* page = screen.build();
        page->ensurePolished();
        QCoreApplication::processEvents();
        const QImage fresh = page->grab().toImage().convertToFormat(QImage::Format_RGB32);
        delete page;
        if (baseline.size() != fresh.size()) {
            std::cerr << "sigmos design screenshots: " << name.toStdString() << " changed size ("
                      << baseline.width() << 'x' << baseline.height() << " -> " << fresh.width()
                      << 'x' << fresh.height() << ")\n";
            ok = false;
            continue;
        }
        const sigmos::ui::ScreenDifference difference =
            sigmos::ui::compareScreen(fresh, baseline, sigmos::ui::kScreenshotChannelTolerance);
        ++compared;
        const double share = difference.share(fresh.width(), fresh.height());
        if (share > sigmos::ui::kScreenshotMaxMovedPercent) {
            std::cerr << "sigmos design screenshots: " << name.toStdString() << " moved ("
                      << QString::number(share, 'f', 3).toStdString() << "% of the pixels, "
                      << difference.moved << " px in x=" << difference.left << ".." << difference.right
                      << ", y=" << difference.top << ".." << difference.bottom << ")\n";
            ok = false;
        }
    }
    if (ok) {
        std::cout << "sigmos design screenshots: " << compared
                  << " design screens match the baselines\n";
    }
    return ok;
}

DesignPreview::DesignPreview(sigmos::Language language, QWidget* parent) : QDialog(parent) {
    setWindowTitle(QStringLiteral("Design preview"));
    resize(1120, 820);
    loadDesignFonts();

    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(12, 12, 12, 12);
    layout->setSpacing(8);

    auto* header = new QHBoxLayout;
    header->setSpacing(8);
    auto* caption = new QLabel(QStringLiteral("Screen"));
    screenBox_ = new QComboBox;
    screenBox_->setObjectName(QStringLiteral("designScreenSelector"));
    screenBox_->addItems(screenNames());
    sizeLabel_ = new QLabel;
    sizeLabel_->setObjectName(QStringLiteral("designScreenSize"));
    header->addWidget(caption);
    header->addWidget(screenBox_, 1);
    header->addWidget(sizeLabel_);
    layout->addLayout(header);

    scroll_ = new QScrollArea;
    scroll_->setObjectName(QStringLiteral("designScreenCanvas"));
    scroll_->setWidgetResizable(false);
    scroll_->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    layout->addWidget(scroll_, 1);

    connect(screenBox_, &QComboBox::currentIndexChanged, this, &DesignPreview::showScreen);
    showScreen(0);
    // The dialog is built when it is opened, so it takes the language it is opened in: the title and
    // the one label go through the same table as the rest of the interface, and Arabic mirrors it.
    applyLanguage(*this, language);
}

void DesignPreview::showScreen(int index) {
    if (index < 0 || index >= static_cast<int>(sizeof(kScreens) / sizeof(kScreens[0]))) {
        return;
    }
    QWidget* page = kScreens[index].build();
    scroll_->setWidget(page);
    scroll_->setWidgetResizable(false);
    sizeLabel_->setText(QStringLiteral("%1 \u00b7 %2").arg(page->width()).arg(page->height()));
}

} // namespace sigmos::ui
