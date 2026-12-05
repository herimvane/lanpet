#include "PetPicker.h"
#include "SpriteKitten.h"
#include "Ux.h"

#include <QDesktopServices>
#include <QDir>
#include <QGuiApplication>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPainter>
#include <QPushButton>
#include <QScreen>
#include <QStyledItemDelegate>
#include <QTimer>
#include <QUrl>
#include <QVBoxLayout>

#include <memory>

namespace {

const QSize kCell(96, 108); // one pet in the grid
const int kThumb = 64;
const int kPreview = 190;
const int kColumns = 4;

// A tile: the pet's face, its name under it, a dot when it is the one in use; red name when
// the pack cannot be used yet.
class TileDelegate : public QStyledItemDelegate
{
public:
    using QStyledItemDelegate::QStyledItemDelegate;
    QSize sizeHint(const QStyleOptionViewItem &, const QModelIndex &) const override { return kCell; }
    void paint(QPainter *p, const QStyleOptionViewItem &option, const QModelIndex &index) const override
    {
        const Ux::Tokens &t = Ux::tokens();
        p->save();
        p->setRenderHint(QPainter::Antialiasing);
        const QRectF r = QRectF(option.rect).adjusted(3, 3, -3, -3);
        const bool selected = option.state & QStyle::State_Selected;
        const bool hot = option.state & QStyle::State_MouseOver;
        p->setPen(selected ? QPen(t.accent, 1.6) : Qt::NoPen);
        p->setBrush(selected ? t.accentSoft : hot ? t.hover : Qt::transparent);
        p->drawRoundedRect(r, 10, 10);
        const QPixmap thumb = index.data(Qt::DecorationRole).value<QPixmap>();
        const QRectF thumbRect(r.center().x() - kThumb / 2.0, r.top() + 6, kThumb, kThumb);
        if (!thumb.isNull())
            p->drawPixmap(thumbRect.toRect(), thumb);
        if (index.data(Qt::UserRole + 1).toBool()) { // in use: a small dot in the corner
            p->setPen(QPen(t.bg, 2));
            p->setBrush(t.accent);
            p->drawEllipse(QPointF(r.right() - 10, r.top() + 10), 5, 5);
        }
        QFont f = option.font;
        f.setPixelSize(12);
        f.setWeight(selected ? QFont::DemiBold : QFont::Normal);
        p->setFont(f);
        p->setPen(index.data(Qt::UserRole + 2).toBool() ? t.text : t.danger);
        const QRectF name(r.left() + 4, thumbRect.bottom() + 6, r.width() - 8, 18);
        p->drawText(name, Qt::AlignCenter,
                    QFontMetrics(f).elidedText(index.data(Qt::DisplayRole).toString(), Qt::ElideRight, int(name.width())));
        p->restore();
    }
};

struct Picker
{
    Ux::CardDialog *dialog = nullptr;
    QListWidget *grid = nullptr;
    QPushButton *use = nullptr;
    QTimer *timer = nullptr;
    std::shared_ptr<QString> chosen = std::make_shared<QString>(); // what "使用" picks (a usable pack)
};

// The dialog: a search box and a grid of pets on the left, the selected one walking on the
// right with its name and what it is.
Picker buildPicker(const QList<PetPack> &packs, const QString &currentId, const QString &userDir)
{
    Picker k;
    auto *d = new Ux::CardDialog(QStringLiteral("换个宠物"),
                                 QStringLiteral("%1 只宠物。把宠物包文件夹放进宠物文件夹就能在这里看到。").arg(packs.size()));
    k.dialog = d;

    auto *row = new QHBoxLayout;
    row->setSpacing(18);

    // left: search and the grid
    auto *left = new QVBoxLayout;
    left->setSpacing(8);
    auto *search = new QLineEdit;
    search->setPlaceholderText(QStringLiteral("搜索名字"));
    search->setClearButtonEnabled(true);
    left->addWidget(search);
    auto *grid = new QListWidget;
    k.grid = grid;
    grid->setObjectName("choices");
    grid->setItemDelegate(new TileDelegate(grid));
    grid->setViewMode(QListView::IconMode);
    grid->setFlow(QListView::LeftToRight);
    grid->setWrapping(true);
    grid->setResizeMode(QListView::Adjust);
    grid->setMovement(QListView::Static);
    grid->setGridSize(kCell);
    grid->setUniformItemSizes(true);
    grid->setSpacing(0);
    grid->setMouseTracking(true);
    grid->viewport()->setAttribute(Qt::WA_Hover);
    grid->setFrameShape(QFrame::NoFrame);
    grid->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    grid->setVerticalScrollMode(QAbstractItemView::ScrollPerPixel);
    grid->setFixedWidth(kColumns * kCell.width() + 14); // (room for the scroll bar)
    grid->setFixedHeight(3 * kCell.height() + 4);        // three rows, then it scrolls
    for (int i = 0; i < packs.size(); ++i) {
        const PetPack &pack = packs[i];
        auto *item = new QListWidgetItem(pack.name);
        item->setData(Qt::DecorationRole, PetPacks::thumbnail(pack, kThumb));
        item->setData(Qt::UserRole, i);
        item->setData(Qt::UserRole + 1, pack.id == currentId);
        item->setData(Qt::UserRole + 2, pack.usable());
        item->setToolTip(pack.name);
        grid->addItem(item);
    }
    left->addWidget(grid);
    row->addLayout(left);

    // right: the selected pet walking, its name and what it is
    auto *side = new QVBoxLayout;
    side->setSpacing(6);
    auto *stage = new QLabel;
    stage->setFixedSize(kPreview + 70, kPreview);
    stage->setAlignment(Qt::AlignCenter);
    side->addWidget(stage, 0, Qt::AlignHCenter);
    auto *name = new QLabel;
    QFont big = name->font();
    big.setPixelSize(17);
    big.setWeight(QFont::DemiBold);
    name->setFont(big);
    side->addWidget(name);
    auto *meta = new QLabel;
    meta->setObjectName("hint");
    side->addWidget(meta);
    auto *about = new QLabel;
    about->setWordWrap(true);
    about->setAlignment(Qt::AlignLeft | Qt::AlignTop);
    about->setFixedWidth(kPreview + 70);
    side->addWidget(about);
    side->addStretch();
    row->addLayout(side);
    d->body()->addLayout(row);

    auto *folder = new QPushButton(QStringLiteral("打开宠物文件夹"));
    folder->setProperty("role", "secondary");
    folder->setCursor(Qt::PointingHandCursor);
    folder->setAutoDefault(false);
    folder->setToolTip(QDir::toNativeSeparators(userDir) + QStringLiteral("\n把宠物包文件夹放进这里，重新打开本窗口即可看到"));
    QObject::connect(folder, &QPushButton::clicked, d, [userDir] {
        QDir().mkpath(userDir);
        QDesktopServices::openUrl(QUrl::fromLocalFile(userDir));
    });
    d->setFooter(folder);
    QPushButton *cancel = d->addButton(QStringLiteral("取消"), Ux::CardDialog::Role::Secondary);
    k.use = d->addButton(QStringLiteral("使用"), Ux::CardDialog::Role::Primary);
    QObject::connect(cancel, &QPushButton::clicked, d, &QDialog::reject);
    QObject::connect(k.use, &QPushButton::clicked, d, &QDialog::accept);

    // the walking preview
    auto preview = std::make_shared<SpriteKitten>();
    auto clock = std::make_shared<double>(0);
    k.timer = new QTimer(d);
    const qreal dpr = qMax(d->devicePixelRatioF(), qGuiApp->devicePixelRatio());
    auto draw = [stage, preview, clock, dpr] {
        QPixmap pm(QSize(stage->width(), stage->height()) * dpr);
        pm.setDevicePixelRatio(dpr);
        pm.fill(Qt::transparent);
        if (preview->has(QStringLiteral("walk")) || preview->has(QStringLiteral("idle_sit"))) {
            QPainter p(&pm);
            p.setRenderHint(QPainter::SmoothPixmapTransform);
            p.translate(stage->width() / 2.0, stage->height() - 12);
            preview->paint(p, preview->has(QStringLiteral("walk")) ? KittenAction::Walk : KittenAction::Sit, *clock, 0, 1,
                           *clock, 0, 0, 1.0);
        }
        stage->setPixmap(pm);
    };
    QObject::connect(k.timer, &QTimer::timeout, d, [clock, draw] {
        *clock += 1.0 / 30;
        draw();
    });

    QPushButton *use = k.use;
    auto chosen = k.chosen;
    auto select = [packs, currentId, preview, clock, draw, dpr, name, meta, about, use, chosen](int i) {
        if (i < 0 || i >= packs.size())
            return;
        const PetPack &pack = packs[i];
        *chosen = pack.usable() ? pack.id : QString();
        preview->load(pack.dir, kPreview - 20, dpr, {QStringLiteral("walk"), QStringLiteral("idle_sit")});
        *clock = 0;
        draw();
        name->setText(pack.name);
        const QString from = pack.builtIn ? QStringLiteral("内置") : pack.synced ? QStringLiteral("同事那边同步来的")
                                                                                 : QStringLiteral("自己添加的");
        meta->setText(QStringLiteral("%1%2 · %3 个动作%4")
                          .arg(from, pack.author.isEmpty() || pack.builtIn ? QString() : QStringLiteral(" · ") + pack.author)
                          .arg(pack.actions.size())
                          .arg(pack.id == currentId ? QStringLiteral(" · 使用中") : QString()));
        QString text = pack.description;
        if (!pack.usable())
            text = pack.manifestError.isEmpty()
                ? QStringLiteral("还不能用，缺少必需动作：%1").arg(pack.missingRequired.join(QStringLiteral("、")))
                : pack.manifestError;
        else if (!pack.missingRecommended.isEmpty())
            text += (text.isEmpty() ? QString() : QStringLiteral("\n"))
                + QStringLiteral("有 %1 个动作暂时用相近动作代替。").arg(pack.missingRecommended.size());
        about->setText(text);
        use->setEnabled(pack.usable() && pack.id != currentId);
        use->setText(pack.id == currentId ? QStringLiteral("正在使用") : QStringLiteral("使用"));
    };
    QObject::connect(grid, &QListWidget::currentItemChanged, d, [select](QListWidgetItem *item) {
        if (item)
            select(item->data(Qt::UserRole).toInt());
    });
    QObject::connect(grid, &QListWidget::itemActivated, d, [use](QListWidgetItem *) {
        if (use->isEnabled())
            use->click();
    });
    QObject::connect(search, &QLineEdit::textChanged, d, [grid, packs](const QString &text) {
        const QString q = text.trimmed();
        QListWidgetItem *firstShown = nullptr;
        for (int r = 0; r < grid->count(); ++r) {
            QListWidgetItem *item = grid->item(r);
            const int i = item->data(Qt::UserRole).toInt();
            const PetPack &pack = packs[i];
            const bool show = q.isEmpty() || pack.name.contains(q, Qt::CaseInsensitive) || pack.id.contains(q, Qt::CaseInsensitive)
                              || pack.description.contains(q, Qt::CaseInsensitive);
            item->setHidden(!show);
            if (show && !firstShown)
                firstShown = item;
        }
        if (grid->currentItem() && grid->currentItem()->isHidden() && firstShown)
            grid->setCurrentItem(firstShown);
    });

    int start = 0;
    for (int i = 0; i < packs.size(); ++i)
        if (packs[i].id == currentId)
            start = i;
    grid->setCurrentRow(start);
    select(start);
    grid->setFocus();
    return k;
}

} // namespace

QString pickPet(const QList<PetPack> &packs, const QString &currentId, const QString &userDir)
{
    Picker k = buildPicker(packs, currentId, userDir);
    std::unique_ptr<Ux::CardDialog> owner(k.dialog);
    k.timer->start(33);
    if (k.dialog->exec() != QDialog::Accepted)
        return QString();
    return *k.chosen;
}

QImage renderPetPicker(const QList<PetPack> &packs, const QString &currentId)
{
    Picker k = buildPicker(packs, currentId, QDir::tempPath());
    std::unique_ptr<Ux::CardDialog> owner(k.dialog);
    k.dialog->adjustSize();
    k.dialog->resize(k.dialog->sizeHint());
    return k.dialog->grab().toImage();
}
