// Study Pet - 야간 픽셀 테마
// 펫 성장 및 저장 로직은 Model.h에서 관리한다.

#include <memory>
#include "Model.h"

#include <QRegularExpression>
#include <QCloseEvent>
#include <QtWidgets>
#include <QPainter>
#include <QTimer>

#include <algorithm>
#include <QImage>
#include <QPalette>
#include <QFontDatabase>
#include <QDebug>
#include <vector>
// 공통 UI 컴포넌트
// 기존 C++ 문자열을 Qt 문자열로 변환
// 한글이 깨지지 않도록 UTF-8 사용
static QString q(const std::string& s) {
    return QString::fromUtf8(
        s.data(),
        int(s.size())
    );
}

// 공통 텍스트 컴포넌트
static QLabel* label(
    const QString& text,
    const char* role = ""
) {
    auto* l = new QLabel(text);

    // role에 따라 QSS에서 다른 디자인 적용
    l->setProperty("role", role);

    l->setTextFormat(Qt::PlainText);

    return l;
}

// 공통 버튼 컴포넌트
static QPushButton* button(
    const QString& text,
    bool primary = false
) {
    auto* b = new QPushButton(text);

    // 마우스를 올렸을 때 손 모양 커서 표시
    b->setCursor(Qt::PointingHandCursor);

    // 강조 버튼 여부를 QSS에 전달
    if (primary)
        b->setProperty("primary", true);

    return b;
}

// 공통 카드 컴포넌트
static QFrame* card() {
    auto* f = new QFrame;

    // QSS의 QFrame#card와 연결
    f->setObjectName("card");

    return f;
}
// 펫 캐릭터 및 애니메이션
class PetArt : public QWidget {
    QString kind;
    int stage = 1;
    int tick = 0;
    QTimer timer;

    // 문자 하나가 픽셀 하나의 색을 나타낸다.
    static QColor colorFor(QChar c) {
        switch (c.unicode()) {
            case 'K': return QColor("#332C47");
            case 'Y': return QColor("#FFD15C");
            case 'O': return QColor("#F5A343");
            case 'C': return QColor("#FFF0B9");
            case 'P': return QColor("#FF8398");
            case 'G': return QColor("#74D998");
            case 'D': return QColor("#419C76");
            case 'B': return QColor("#7C91EF");
            case 'S': return QColor("#75D7F2");
            case 'T': return QColor("#3BA7D7");
            case 'W': return QColor("#FFF9EE");
            case 'R': return QColor("#F76C85");
            case 'V': return QColor("#B6A0F4");
            case 'H': return QColor("#D1F6FF");
            default: return QColor(0, 0, 0, 0);
        }
    }

    // 각 캐릭터는 24 x 24 픽셀 배열로 구성된다.
    static std::vector<QString> eggSprite() {
        return {
            "........................",
            "........................",
            "........................",
            ".........CCCCCC.........",
            "........CWWWWWWC........",
            ".......CWHHHWWWWC.......",
            "......CCWWWWWWWWCC......",
            "......CWWWWWWWWWWC......",
            ".....CCPPPWWWWWWWWC.....",
            ".....CWPPPWWWWWWWWC.....",
            "....CCWPPPWWWWWWWWCC....",
            "....CCWWWWWWWWWWWWCC....",
            "...CCCWWWWWWWWBBBWWCC...",
            "...CCWWWWWWWWWBBBWWCC...",
            "...CCWWWWWWWWWBBBWWCC...",
            "...CCWWWWWWWWWWWWWWCC...",
            "...CCCWWWWYYYWWWWWCCC...",
            "...CCCWWWWYYYWWWWWCCC...",
            "....CCCWWWWWWWWWWCCC....",
            ".....CCCCCCCCCCCCCC.....",
            "......CCCCCCCCCCCC......",
            "........................",
            "........................",
            "........................"
        };
    }

    static std::vector<QString> spriteFor(const QString& kind, int stage) {
        if (kind == "Cat") {
            if (stage == 1) return {
            "........................",
            "........................",
            "........................",
            "........................",
            "....YYY...........YYY...",
            "....YYYY.........YYYY...",
            "....YPPYY.......YYPPY...",
            "....YPPYYY.....YYYPPY...",
            "....YPPYYYYYYYYYYYPPY...",
            "....YYYYYYYYYYYYYYYYY...",
            "...YYYYYYYYYYYYYYYYYY...",
            "...YYYYYWKYYYYYWKYYYY...",
            "..YYYYYYKKYYYYYKKYYYYY..",
            "..YYYYYYKKYYYYYKKYYYYY..",
            "..YYYPPPYYYKKYYYYPPPYYO.",
            "..YYYYYYYCKCCKCYYYYYYYO.",
            "...YYOOOOCCCCCCOOOOYYOO.",
            "....YYYYYYYYYYYYYYYYOOO.",
            ".....YYYYYCCCCYYYYYOOOO.",
            "......YYYYCCCCYYYYOOOO..",
            "......YYYYYYYYYYYYOOO...",
            ".......OOOO...OOOO......",
            "........................",
            "........................"
        };
            if (stage == 2) return {
            "........................",
            "........................",
            "........................",
            "........................",
            "....YYY...........YYY...",
            "....YYYY.........YYYY...",
            "....YPPYY.......YYPPY...",
            "....YPPYYY.....YYYPPY...",
            "....YPPYYYOYYOYYYYPPY...",
            "....YYYYYYOYYOYYYYYYY...",
            "...YYYYYYYYYYYYYYYYYY...",
            "...OOOYYWKYYYYYWKYOOO...",
            "..YYYYYYKKYYYYYKKYYYYY..",
            "..YYYYYYKKYYYYYKKYYYYY..",
            "..YYYPPPYYYKKYYYYPPPYYO.",
            "..YYYYYYYCKCCKCYYYYYYYO.",
            "...YYOOOOCCCCCCOOOOYYOO.",
            "....YYYYYYYYYYYYYYYYOOO.",
            ".....YYYYYCCCCYYYYYOOOO.",
            "......YYYYCCCCYYYYOOOO..",
            "......YYYYYYYYYYYYOOO...",
            ".......OOOO...OOOO......",
            "........................",
            "........................"
        };
            return {
            "........................",
            "........................",
            "........................",
            "........................",
            "....OOO...........OOO...",
            "....OOOO.........OOOO...",
            "....OPPOO.......OOPPO...",
            "....OPPOOO.....OOOPPO...",
            "....OPPOOOOKKOOOOOPPO...",
            "....OOOOOOOKKOOOOOOOO...",
            "...OOOOOOOOOOOOOOOOOO...",
            "...KKKOOWKOOOOOWKOKKK...",
            "..OOOOOOKKOOOOOKKOOOOO..",
            "..OKKKOOKKOOOOOKKOKKKO..",
            "..OOOPPPOOOKKOOOOPPPOOK.",
            "..OOOOOOOCKCCKCOOOOOOOK.",
            "...OOKKKKCCCCCCKKKKOOKK.",
            "....OOOOOOOOOOOOOOOOKKK.",
            ".....OOOOOCCCCOOOOOKKKK.",
            "......OKKOCCCCOKKOKKKK..",
            "......OOOOOOOOOOOOKKK...",
            ".......KKKK...KKKK......",
            "........................",
            "........................"
        };
        }
        if (kind == "Dragon") {
            if (stage == 1) return {
            "........................",
            "........................",
            "........................",
            "........................",
            "........................",
            ".....Y..GGGGGGGG..Y.....",
            ".....YYYGGGGGGGGYYY.....",
            ".....YYYYYGGGGYYYYY.....",
            "....GYGGGGGGGGGGGGYG....",
            "....GGGGGGGGGGGGGGGG....",
            "..BGGGGGWKGGGGGWKGGGGB..",
            "..BGGGGGKKGGGGGKKGGGGB..",
            "..BGGGGGKKGGGGGKKGGGGB..",
            "..BGGPPPGGGKKGGGGPPPGB..",
            "..BGGGGGGGKGGKGGGGGGGB..",
            "..BGGGGGGCCCCCCGGGGGGB..",
            "..B.GGGGGCCCCCCGGGGG.B..",
            ".....GGGGGGGGGGGGGG.....",
            "....DDDDDCCCCCCDDDDD....",
            "....DDDDDCCCCCCDDDDD....",
            ".....DGGGCCCCCCGGGD.....",
            ".....DGGGDDDDDDGGGD.....",
            "........................",
            "........................"
        };
            if (stage == 2) return {
            "........................",
            "........................",
            "........................",
            "........................",
            "........................",
            ".....Y..GGGGGGGG..Y.....",
            ".....YYYGGGGGGGGYYY.....",
            ".B...YYYYYGGGGYYYYY...B.",
            ".BB.GYGGGGGGGGGGGGYG.BB.",
            ".BBBGGGGGGGGGGGGGGGGBBB.",
            ".BBGGGGGWKGGGGGWKGGGGBB.",
            ".BBGGGGGKKGGGGGKKGGGGBB.",
            ".BBGGGGGKKGGGGGKKGGGGBB.",
            ".BBGGPPPGGGKKGGGGPPPGBB.",
            ".BBGGGGGGGKGGKGGGGGGGBB.",
            ".BBGGGGGGCCCCCCGGGGGGBB.",
            ".BB.GGGGGCCCCCCGGGGG.BB.",
            ".B...GGGGGGGGGGGGGG...B.",
            "....DDDDDCCCCCCDDDDD....",
            "....DDDDDCCCCCCDDDDD....",
            ".....DGGGCCCCCCGGGD.....",
            ".....DGGGDDDDDDGGGD.....",
            "........................",
            "........................"
        };
            return {
            "........................",
            "........................",
            "........................",
            ".....Y............Y.....",
            ".....YY..........YY.....",
            ".....YYYGGGGGGGGYYY.....",
            ".....YYYYGGVVGGYYYY.....",
            ".V...YYYYYGVVGYYYYY...V.",
            ".VV.GYGGGGYYYYGGGGYG.VV.",
            ".VVVGGGGGGGGGGGGGGGGVVV.",
            ".VVGGGGGWKGGGGGWKGGGGVV.",
            ".VVGGGGGKKGGGGGKKGGGGVV.",
            ".VVGGGGGKKGGGGGKKGGGGVV.",
            ".VVGGPPPGGGKKGGGGPPPGVV.",
            ".VVGGGGGGGKGGKGGGGGGGVV.",
            ".VVGGGGGGCCCCCCGGGGGGVV.",
            ".VV.GGGGGCCCCCCGGGGG.VV.",
            ".V...GGGGGGGGGGGGGG...V.",
            "....DDDDDCCCCCCDDDDD....",
            "....DDDDDCCCCCCDDDDD....",
            ".....DGGGCCCCCCGGGD.....",
            ".....DGGGDDDDDDGGGD.....",
            "........................",
            "........................"
        };
        }
        if (kind == "Slime") {
            if (stage == 1) return {
            "........................",
            "........................",
            "........................",
            "........................",
            "........................",
            ".........SSSSSS.........",
            "........SSSSSSSS........",
            "......SSSSSSSSSSSS......",
            ".....SSHHHHSSSSSSSS.....",
            "....TSHHSSSSSSSSSSST....",
            "...TSSSSSSSSSSSSSSSST...",
            "...TSSSSSSSSSSSSSSSST...",
            "...TSSSSWKSSSSSWKSSST...",
            "...TSSSSKKSSSSSKKSSST...",
            "..TSSSSSKKSSSSSKKSSSST..",
            "..TSSPPPSSSKKSSSSPPPST..",
            "..TSSSSSSSKSSKSSSSSSST..",
            "..TTSSSSSSSSSSSSSSSSTT..",
            "...TTSSSSSSSSSSSSSSTT...",
            "...TTTTTTTTTTTTTTTTTT...",
            "....TTTTTTTTTTTTTTTT....",
            "........................",
            "........................",
            "........................"
        };
            if (stage == 2) return {
            "........................",
            "............Y...........",
            "...........YYY..........",
            "......Y....YYY....Y.....",
            "......YY..YYYYY..YY.....",
            "......YYYYYWWYYYYYY.....",
            ".......YYYYWWYYYYY......",
            ".......YOOOOOOOOOY......",
            ".......YYYYYYYYYYY......",
            "......SSSSSSSSSSSS......",
            ".....SSHHHHSSSSSSSS.....",
            "....TSHHSSSSSSSSSSST....",
            "...TSSSSWKSSSSSWKSSST...",
            "...TSSSSKKSSSSSKKSSST...",
            "...TSSSSKKSSSSSKKSSST...",
            "..TSSPPPSSSKKSSSSPPPST..",
            "..TSSSSSSSKSSKSSSSSSST..",
            "..TTSSSSSSSSSSSSSSSSTT..",
            "...TTSSSSSSSSSSSSSSTT...",
            "...TTTTTTTTTTTTTTTTTT...",
            "....TTTTTTTTTTTTTTTT....",
            "........................",
            "........................",
            "........................"
        };
            return {
            "........................",
            "............Y...........",
            "...........YYY..........",
            "......Y....YYY....Y.....",
            "......YY..YYYYY..YY.....",
            "...Y..YYYYYRRYYYYYY.Y...",
            "..YYY..YYYYRRYYYYY.YYY..",
            ".......YOOOOOOOOOY......",
            ".......YYYYYYYYYYY......",
            "......SSSSSSSSSSSS......",
            ".....SSHHHHSSSSSSSS.....",
            "....TSHHSSSSSSSSSSST....",
            "...TSSSSWKSSSSSWKSSST...",
            "...TSSSSKKSSSSSKKSSST...",
            "...TSSSSKKSSSSSKKSSST...",
            "..TSSPPPSSSKKSSSSPPPST..",
            "..TSSSSSSSKSSKSSSSSSST..",
            "..TTSSSSSSSSSSSSSSSSTT..",
            "...TTSSSSSSSSSSSSSSTT...",
            "...TTTTTTTTTTTTTTTTTT...",
            "....TTTTTTTTTTTTTTTT....",
            "........................",
            "........................",
            "........................"
        };
        }
        return eggSprite();
    }

public:
    PetArt() {
        setMinimumHeight(240);
        setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        connect(&timer, &QTimer::timeout, this, [this] {
            tick = (tick + 1) % 120;
            update();
        });
        timer.start(150);
    }

    // 성장 상태는 Pet 객체에서 읽어오기만 한다.
    void setPet(const Pet* pet) {
        kind = pet ? q(pet->kind()) : QString();
        stage = pet ? pet->stage() : 1;
        update();
    }

protected:
    void paintEvent(QPaintEvent*) override {
        // 작은 캔버스에 그린 뒤 보간 없이 확대해 픽셀 느낌을 유지한다.
        QImage scene(96, 64, QImage::Format_RGB32);
        scene.fill(QColor("#24263D"));
        QPainter p(&scene);
        p.setRenderHint(QPainter::Antialiasing, false);
        auto block = [&](int x, int y, int w, int h, const QColor& color) {
            p.fillRect(x, y, w, h, color);
        };

        // 밤하늘과 작은 달, 별
        block(0, 36, 96, 13, QColor("#2C3048"));
        block(0, 49, 96, 15, QColor("#303F42"));
        block(0, 49, 96, 2, QColor("#526D59"));
        const QColor moon("#FFE6A0");
        block(73, 7, 7, 2, moon);
        block(71, 9, 11, 7, moon);
        block(73, 16, 7, 2, moon);
        block(78, 6, 6, 8, QColor("#24263D"));
        const QPoint stars[] = {{9,8},{23,15},{38,5},{58,12},{89,24},{8,31},{65,25},{34,24}};
        for (int i = 0; i < 8; ++i) {
            const QColor c((tick / 4 + i) % 4 == 0 ? "#FFE7A0" : "#8189B1");
            block(stars[i].x(), stars[i].y(), 1, 1, c);
        }
        block(15, 22, 3, 1, QColor("#B6A0F4"));
        block(16, 21, 1, 3, QColor("#B6A0F4"));

        // 풀과 작은 꽃
        for (int x = 4; x < 96; x += 11) {
            block(x, 53 + x % 6, 2, 2, QColor("#506A55"));
        }
        for (int x : {8, 84}) {
            block(x, 47, 1, 5, QColor("#81B882"));
            block(x - 1, 46, 3, 2, QColor("#F18AA8"));
            block(x, 46, 1, 1, QColor("#FFE5A0"));
        }
        block(34, 54, 28, 2, QColor("#233033"));
        block(37, 53, 22, 4, QColor("#233033"));

        // 펫은 2픽셀 단위로 가볍게 움직인다.
        const auto sprite = kind.isEmpty() ? eggSprite() : spriteFor(kind, stage);
        const int bob = tick % 8 < 4 ? 0 : 1;
        for (int y = 0; y < 24; ++y) {
            for (int x = 0; x < 24; ++x) {
                const QColor color = colorFor(sprite[y][x]);
                if (color.alpha()) block(24 + x * 2, 4 + y * 2 - bob, 2, 2, color);
            }
        }
        p.end();

        QPainter screen(this);
        screen.setRenderHint(QPainter::SmoothPixmapTransform, false);
        screen.fillRect(rect(), QColor("#20212C"));
        // 정수 배율로 확대하고 남는 공간은 배경색으로 채운다.
        const int scale = std::max(1, std::min(width() / 96, height() / 64));
        const QSize size(96 * scale, 64 * scale);
        const QRect target((width() - size.width()) / 2,
                           (height() - size.height()) / 2,
                           size.width(), size.height());
        screen.drawImage(target, scene);
    }
};

class MainWindow : public QWidget {
    // 기존 Tracker 객체 사용
    Tracker tracker;

    QString savePath;

    // 기존 Storage 객체 관리
    std::unique_ptr<Storage> storage;
    // 화면에 표시되는 위젯들
    // 펫 선택 콤보박스
    QComboBox* pets;

    // 픽셀 캐릭터 위젯
    PetArt* art;

    // 펫 정보
    QLabel* name;
    QLabel* species;
    QLabel* speech;

    // 상단 통계 카드
    QLabel* day;
    QLabel* streak;
    QLabel* pending;

    // 하단 통계
    QLabel* summary;

    // 경험치 표시
    QLabel* exp;

    // 상태 메시지
    QLabel* notice;

    // 경험치 프로그레스 바
    QProgressBar* bar;

    // 할 일 목록
    QListWidget* tasks;

    // 할 일 완료 버튼
    QPushButton* complete;

    // 현재 선택한 펫 번호
    int selected = 0;

    // 저장 파일 불러오기 실패 여부
    bool loadFailed = false;
    // 하단 상태 메시지 갱신
    void status(const QString& message) {
        notice->setText(message);
    }
    // 저장 함수

    // 실제 저장은 기존 Storage::save()가 담당한다.
    bool save(bool show = false) {

        bool ok = storage->save(tracker);

        if (show || !ok) {
            status(
                ok
                    ? "저장했어요!"
                    : "저장 실패: 저장 폴더를 확인해 주세요."
            );
        }

        return ok;
    }
    // refresh()

    // 기존 Tracker의 데이터를 읽어서
    // 모든 화면 요소를 갱신한다.

    // 경험치 계산이나 진화 처리는 하지 않는다.
    void refresh() {
        // 상단 DAY / STREAK / TODO 갱신
        day->setText(
            QString::number(tracker.getDay())
            + "일째"
        );

        streak->setText(
            QString::number(tracker.getStreak())
            + "일"
        );

        pending->setText(
            QString::number(tracker.pendingCount())
            + "개"
        );
        // 하단 통계 갱신
        summary->setText(
            QString(
                "완료 %1개   ·   총 %2분   ·   펫 %3마리"
            )
            .arg(tracker.getCompletedCount())
            .arg(tracker.getTotalMinutes())
            .arg(tracker.petCount())
        );
        // 펫 선택 콤보박스 갱신
        {
            // 콤보박스 값을 변경하는 동안
            // 이벤트가 다시 발생하는 것을 방지한다.
            QSignalBlocker block(pets);

            pets->clear();

            for (int i = 0; i < tracker.petCount(); ++i) {

                pets->addItem(
                    q(tracker.petAt(i)->getName())
                );
            }

            selected = qBound(
                0,
                selected,
                qMax(0, tracker.petCount() - 1)
            );

            pets->setCurrentIndex(
                tracker.petCount()
                    ? selected
                    : -1
            );
        }
        // 현재 펫 정보 조회
        const Pet* p = tracker.petAt(selected);

        // 픽셀 캐릭터 갱신
        art->setPet(p);

        // 펫 이름
        name->setText(
            p
                ? q(p->getName())
                : "첫 친구를 만나볼까요?"
        );

        // 레벨 및 진화 상태
        species->setText(
            p
                ? QString("Lv. %1  ·  %2")
                    .arg(p->getLevel())
                    .arg(q(p->species()))
                : "새로운 시작"
        );

        // 펫 대사
        speech->setText(
            p
                ? q(p->speak())
                : "할 일을 완료하면 펫이 자라나요!"
        );
        // 경험치 프로그레스 바 갱신
        // 기존 expToNext() 사용
        bar->setRange(
            0,
            p ? p->expToNext() : 50
        );

        // 기존 getExp() 사용
        bar->setValue(
            p ? p->getExp() : 0
        );

        exp->setText(
            p
                ? QString("%1 / %2 EXP")
                    .arg(p->getExp())
                    .arg(p->expToNext())
                : "0 / 50 EXP"
        );
        // 할 일 목록 갱신
        // 이전 선택 위치 저장
        int old = tasks->currentRow();

        tasks->clear();

        for (int i = 0; i < tracker.taskCount(); ++i) {

            const Task* t = tracker.taskAt(i);

            // 완료 여부와 제목, 종류, 시간, 보상 표시
            auto* item = new QListWidgetItem(

                (
                    t->isDone()
                        ? QString("☑  ")
                        : QString("○  ")
                )

                + q(t->getTitle())

                + QString("\n   %1 · %2분 · +%3 EXP")
                    .arg(q(t->category()))
                    .arg(t->getMinutes())
                    .arg(t->reward())
            );

            // 할 일 카드 높이
            item->setSizeHint(QSize(0, 68));

            // 완료한 할 일은 초록색
            if (t->isDone())
                item->setForeground(
                    QColor("#8FD3A3")
                );

            tasks->addItem(item);
        }

        // 이전 선택 위치 복원
        if (tasks->count()) {
            tasks->setCurrentRow(
                qBound(
                    0,
                    old,
                    tasks->count() - 1
                )
            );
        }

        // 완료 버튼 활성화 여부 확인
        updateComplete();
    }
    // 완료 버튼 활성화 여부

    // 펫이 있고, 미완료 상태의 할 일을
    // 선택한 경우에만 버튼을 활성화한다.
    void updateComplete() {

        auto* t = tracker.taskAt(
            tasks->currentRow()
        );

        complete->setEnabled(
            tracker.petCount() > 0
            && t
            && !t->isDone()
        );
    }
    // 펫 입양 팝업

    // 기존 adoptMenu() 대신 사용하는 함수
    // cin으로 입력받는 방식에서 GUI 입력창으로 변경
    void adopt() {

        QDialog d(this);

        d.setWindowTitle("새 친구 입양");

        // 팝업 세로 레이아웃
        auto* l = new QVBoxLayout(&d);

        l->addWidget(
            label(
                "새 친구 만나기",
                "heading"
            )
        );

        // 펫 종류 선택
        QComboBox k;

        k.addItems({
            "고양이  ·  Cat",
            "드래곤  ·  Dragon",
            "슬라임  ·  Slime"
        });

        // 펫 이름 입력창
        QLineEdit n;

        n.setPlaceholderText(
            "펫 이름 (공백 없이)"
        );

        // GUI 입력 길이 제한
        n.setMaxLength(30);

        l->addWidget(&k);
        l->addWidget(&n);

        // 입양 버튼
        auto* b = button("입양하기", true);

        l->addWidget(b);
        // 입양 버튼 클릭 이벤트
        connect(
            b,
            &QPushButton::clicked,
            &d,
            [&] {

                // 이름이 비어 있거나 공백이 포함되면
                // 기존 저장 형식과 맞지 않으므로 입력 제한
                if (
                    n.text().trimmed().isEmpty()
                    ||
                    n.text().trimmed().contains(
                        QRegularExpression("\\s")
                    )
                ) {

                    QMessageBox::warning(
                        &d,
                        "이름 확인",
                        "이름은 공백 없이 입력해 주세요."
                    );

                    n.setFocus();

                    return;
                }

                d.accept();
            }
        );

        // 입양 팝업 최소 너비
        d.setMinimumWidth(330);

        // 사용자가 취소하면 함수 종료
        if (d.exec() != QDialog::Accepted)
            return;
        // 기존 createPet(), adoptPet() 호출
        const char* kinds[] = {
            "Cat",
            "Dragon",
            "Slime"
        };

        tracker.adoptPet(
            createPet(
                kinds[k.currentIndex()],
                n.text().trimmed().toStdString()
            )
        );

        // 새롭게 입양한 펫 선택
        selected = tracker.petCount() - 1;

        // 화면 갱신
        refresh();

        status(
            "새 친구가 찾아왔어요!"
        );
    }
    // 할 일 추가 팝업

    // 기존 addTaskMenu() 대신 사용
    void addTask() {

        QDialog d(this);

        d.setWindowTitle("할 일 추가");

        auto* l = new QFormLayout(&d);

        // 할 일 종류 선택
        QComboBox k;

        k.addItems({
            "공부 (+2 EXP/분)",
            "운동 (+3 EXP/분)",
            "독서 (+1 EXP/분 +10)"
        });

        // 할 일 제목 입력창
        QLineEdit title;

        title.setPlaceholderText(
            "예: 객체지향 프로그래밍 복습"
        );

        title.setMaxLength(120);

        // 활동 시간 입력창
        QSpinBox minutes;

        // GUI에서 최소 1분, 최대 1440분으로 제한
        minutes.setRange(1, 1440);

        // 기본 시간 30분
        minutes.setValue(30);

        minutes.setSuffix("분");

        // 팝업 화면 배치
        l->addRow("종류", &k);
        l->addRow("할 일", &title);
        l->addRow("시간", &minutes);

        // 추가 버튼
        auto* b = button("추가하기", true);

        l->addRow(b);

        // 추가 버튼 클릭 이벤트
        connect(
            b,
            &QPushButton::clicked,
            &d,
            [&] {

                // 제목이 비어 있으면 입력 요청
                if (title.text().trimmed().isEmpty()) {
                    title.setFocus();
                    return;
                }

                d.accept();
            }
        );

        // 팝업 최소 너비
        d.setMinimumWidth(420);

        if (d.exec() != QDialog::Accepted)
            return;
        // 기존 Task 자식 클래스 객체를 생성
        auto t = title.text()
                      .trimmed()
                      .toStdString();

        int m = minutes.value();

        Task* task =
            k.currentIndex() == 0

                ? static_cast<Task*>(
                    new StudyTask(t, m)
                  )

                : k.currentIndex() == 1

                    ? static_cast<Task*>(
                        new ExerciseTask(t, m)
                      )

                    : static_cast<Task*>(
                        new ReadingTask(t, m)
                      );

        // 기존 addTask() 호출
        tracker.addTask(task);

        refresh();

        // 새롭게 추가한 할 일 선택
        tasks->setCurrentRow(
            tasks->count() - 1
        );

        status(
            "새로운 할 일을 추가했어요."
        );
    }
    // 할 일 완료

    // 기존 completeMenu() 대신 사용
    // 경험치 계산은 기존 completeTask()에서 담당
    void finish() {

        try {

            QString result = q(
                tracker.completeTask(
                    tasks->currentRow(),
                    selected
                )
            );

            // 변경된 펫 상태 및 할 일 목록 갱신
            refresh();

            status(result.trimmed());

            // 레벨업 및 진화 팝업
            if (result.contains("레벨 업!")) {

                QMessageBox::information(
                    this,

                    result.contains("진화")
                        ? "EVOLUTION!"
                        : "LEVEL UP!",

                    result
                );
            }

        } catch (const exception& e) {

            // 기존 예외 처리 결과를
            // GUI 팝업으로 출력
            QMessageBox::warning(
                this,
                "확인",
                q(e.what())
            );
        }
    }
    // 펫 순위 팝업

    // 기존 ranking()은 콘솔 출력용이므로
    // rankedPets()로 데이터를 가져와 GUI에 표시한다.
    // 정렬 기준은 기존 higherFirst()를 사용한다.
    void rank() {

        QDialog d(this);

        d.setWindowTitle("펫 순위");

        auto* l = new QVBoxLayout(&d);

        l->addWidget(
            label("나의 펫 순위", "heading")
        );

        QListWidget list;

        int i = 0;

        // 정렬된 펫 목록 조회
        for (auto* p : tracker.rankedPets()) {

            list.addItem(
                QString(
                    "%1위   %2   ·   Lv.%3   ·   %4 EXP"
                )

                .arg(++i)
                .arg(q(p->getName()))
                .arg(p->getLevel())
                .arg(p->getExp())
            );
        }

        // 펫이 없는 경우
        if (!i) {
            list.addItem(
                "아직 입양한 펫이 없어요."
            );
        }

        l->addWidget(&list);

        auto* b = button("닫기");

        l->addWidget(b);

        connect(
            b,
            &QPushButton::clicked,
            &d,
            &QDialog::accept
        );

        // 순위 팝업 크기
        d.resize(420, 340);

        d.exec();
    }

protected:
    // 프로그램 종료 이벤트

    // 창을 닫으면 기존 저장 함수를 호출한다.
    void closeEvent(QCloseEvent* e) override {

        if (save()) {

            e->accept();

        } else if (

            QMessageBox::question(
                this,
                "저장 실패",
                "저장하지 못했어요. 그래도 종료할까요?"
            ) == QMessageBox::Yes

        ) {

            e->accept();

        } else {

            e->ignore();
        }
    }

public:
    // MainWindow 생성자

    // 전체 프로그램의 화면 배치를 담당한다.

    // 레이아웃을 수정하고 싶으면 이 부분을 수정하면 된다.
    MainWindow() {
        // 메인 창 설정
        setWindowTitle(
            "Study Pet"
        );

        // 최초 실행 크기
        resize(1040, 760);

        // 최소 크기
        setMinimumSize(900, 700);

        // QSS와 연결
        setObjectName("mainWindow");
        // 저장 파일 경로 설정
        QString dir =
            QStandardPaths::writableLocation(
                QStandardPaths::AppDataLocation
            );

        // 앱 데이터 폴더 생성
        QDir().mkpath(dir);

        // 기존 저장 포맷을 사용하는 파일
        savePath = QDir(dir).filePath(
            "pets-original.txt"
        );

        storage.reset(
            new Storage(
                savePath.toStdString()
            )
        );

        // 프로그램 시작 시 기존 데이터 불러오기
        if (
            QFileInfo::exists(savePath)
            &&
            !storage->load(tracker)
        ) {

            loadFailed = true;

            // 기존 파일을 덮어쓰지 않도록
            // 별도의 복구 경로 사용
            savePath = QDir(dir).filePath(

                "pets-recovery-"

                + QDateTime::currentDateTime()
                    .toString("yyyyMMdd-hhmmss-zzz")

                + ".txt"
            );

            storage.reset(
                new Storage(
                    savePath.toStdString()
                )
            );
        }
        // 전체 화면 레이아웃

        // QVBoxLayout : 위에서 아래로 배치
        // QHBoxLayout : 왼쪽에서 오른쪽으로 배치
        auto* root = new QVBoxLayout(this);

        // 왼쪽, 위, 오른쪽, 아래 여백
        root->setContentsMargins(
            24, 20, 24, 18
        );

        // 전체 컴포넌트 간격
        root->setSpacing(16);
        // HEADER
        // 상단 제목 및 순위 / 불러오기 / 저장 버튼
        auto* header = new QHBoxLayout;

        auto* titleCol = new QVBoxLayout;

        titleCol->setSpacing(2);

        // 메인 제목
        titleCol->addWidget(
            label("Study Pet", "brand")
        );

        // 서브 제목
        titleCol->addWidget(
            label(
                "오늘도 조금씩, 함께 성장해요.",
                "muted"
            )
        );

        header->addLayout(titleCol);

        // 제목과 오른쪽 버튼 사이 공간
        header->addStretch();

        // 상단 버튼 생성
        auto* saveBtn = button("저장");

        auto* rankBtn = button("펫 순위");

        auto* loadBtn = button("불러오기");

        // 버튼 배치 순서
        header->addWidget(rankBtn);
        header->addWidget(loadBtn);
        header->addWidget(saveBtn);

        root->addLayout(header);
        // STATS
        // DAY / STREAK / TODO 카드
        auto* stats = new QHBoxLayout;

        stats->setSpacing(10);

        // 통계 카드를 만드는 공통 함수
        auto stat = [&](
            QString caption,
            QLabel*& out,
            QString tone
        ) {

            auto* f = card();

            // 카드별 색상 지정
            f->setProperty("tone", tone);

            auto* v = new QVBoxLayout(f);

            // 카드 내부 여백
            v->setContentsMargins(
                16, 12, 16, 12
            );

            v->setSpacing(3);

            // 카드 제목
            v->addWidget(
                label(caption, "muted")
            );

            // 카드 숫자
            out = label("—", "metric");

            v->addWidget(out);

            // 세 카드의 크기를 동일하게 배치
            stats->addWidget(f, 1);
        };

        // 통계 카드 3개 생성
        stat("함께한 날", day, "blue");

        stat("연속 달성", streak, "green");

        stat("남은 할 일", pending, "pink");

        root->addLayout(stats);
        // BODY
        // 왼쪽 펫 화면 / 오른쪽 할 일 화면
        auto* body = new QHBoxLayout;

        // 두 카드 사이 간격
        body->setSpacing(14);
        // LEFT CARD
        // 펫 캐릭터, 펫 정보, 경험치, 입양 버튼
        auto* left = card();

        auto* lv = new QVBoxLayout(left);

        // 카드 내부 여백
        lv->setContentsMargins(
            16, 16, 16, 16
        );

        lv->setSpacing(10);
        // 펫 카드 상단
        auto* petHead = new QHBoxLayout;

        petHead->addWidget(
            label("나의 작은 친구", "eyebrow")
        );

        petHead->addStretch();

        // 펫 선택 콤보박스
        pets = new QComboBox;

        pets->setMinimumWidth(140);

        petHead->addWidget(pets);

        lv->addLayout(petHead);
        // 픽셀 캐릭터
        art = new PetArt;

        lv->addWidget(art, 1);
        // 펫 이름
        name = label("", "petname");

        name->setAlignment(
            Qt::AlignCenter
        );

        lv->addWidget(name);
        // 펫 레벨 및 진화 상태
        species = label("", "muted");

        species->setAlignment(
            Qt::AlignCenter
        );

        lv->addWidget(species);
        // 경험치 텍스트
        exp = label("", "muted");

        exp->setAlignment(
            Qt::AlignRight
        );

        lv->addWidget(exp);
        // 경험치 바
        bar = new QProgressBar;

        // 프로그레스 바 내부 숫자 숨기기
        bar->setTextVisible(false);

        // 경험치 바 높이
        bar->setFixedHeight(9);

        lv->addWidget(bar);
        // 펫 대사
        speech = label("", "speech");

        // 긴 문장은 자동 줄바꿈
        speech->setWordWrap(true);

        speech->setAlignment(
            Qt::AlignCenter
        );

        lv->addWidget(speech);
        // 펫 입양 버튼
        auto* adoptBtn = button(
            "+ 새 친구 입양",
            true
        );

        lv->addWidget(adoptBtn);

        // // 왼쪽 카드 크기 비율
        body->addWidget(left, 5);
        // RIGHT CARD
        // 오늘의 할 일 화면
        auto* right = card();

        auto* rv = new QVBoxLayout(right);

        rv->setContentsMargins(
            16, 16, 16, 16
        );

        rv->setSpacing(10);
        // 할 일 화면 상단
        auto* rh = new QHBoxLayout;

        rh->addWidget(
            label(
                "오늘의 할 일",
                "heading"
            )
        );

        rh->addStretch();

        // 할 일 추가 버튼
        auto* addBtn = button(
            "+ 추가",
            true
        );

        rh->addWidget(addBtn);

        rv->addLayout(rh);

        // 화면 안내 문구
        rv->addWidget(
            label(
                "할 일을 선택하고 완료하면 친구에게 경험치가 쌓여요.",
                "muted"
            )
        );
        // 할 일 목록
        tasks = new QListWidget;

        // 할 일 사이 간격
        tasks->setSpacing(4);

        // 한 번에 하나의 할 일만 선택
        tasks->setSelectionMode(
            QAbstractItemView::SingleSelection
        );

        rv->addWidget(tasks, 1);
        // 할 일 완료 버튼
        complete = button(
            "☑ 할 일 완료",
            true
        );

        // QSS에서 초록색 버튼으로 구분
        complete->setProperty(
            "mint",
            true
        );

        rv->addWidget(complete);
        // 다음 날 버튼
        auto* nextBtn = button(
            "하루 마무리하기"
        );

        rv->addWidget(nextBtn);

        // // 오른쪽 카드 크기 비율
        // 현재 왼쪽 : 오른쪽 = 5 : 6
        body->addWidget(right, 6);

        root->addLayout(body, 1);
        // FOOTER
        // 하단 통계 및 상태 메시지
        summary = label("", "muted");

        root->addWidget(summary);

        notice = label(
            "작은 발걸음도 충분히 멋져요.",
            "notice"
        );

        notice->setWordWrap(true);

        root->addWidget(notice);
        // 이벤트 연결

        // Qt의 Signal / Slot 방식 사용
        // 버튼 클릭 등의 이벤트가 발생하면
        // 해당 함수를 실행하도록 연결한다.
        // 펫 선택 변경
        connect(
            pets,

            qOverload<int>(
                &QComboBox::currentIndexChanged
            ),

            this,

            [this](int i) {

                if (i >= 0) {

                    selected = i;

                    refresh();
                }
            }
        );
        // 할 일 선택 변경
        connect(
            tasks,
            &QListWidget::currentRowChanged,
            this,

            [this](int) {

                updateComplete();
            }
        );
        // 펫 입양 버튼
        connect(
            adoptBtn,
            &QPushButton::clicked,
            this,

            [this] {
                adopt();
            }
        );
        // 할 일 추가 버튼
        connect(
            addBtn,
            &QPushButton::clicked,
            this,

            [this] {
                addTask();
            }
        );
        // 할 일 완료 버튼
        connect(
            complete,
            &QPushButton::clicked,
            this,

            [this] {
                finish();
            }
        );
        // 펫 순위 버튼
        connect(
            rankBtn,
            &QPushButton::clicked,
            this,

            [this] {
                rank();
            }
        );
        // 저장 버튼
        connect(
            saveBtn,
            &QPushButton::clicked,
            this,

            [this] {
                save(true);
            }
        );
        // 불러오기 버튼
        connect(
            loadBtn,
            &QPushButton::clicked,
            this,

            [this] {

                // 저장된 파일이 없는 경우
                if (!QFileInfo::exists(savePath)) {

                    status(
                        "저장된 파일이 없어요."
                    );

                    return;
                }

                // 기존 데이터가 삭제되므로 사용자 확인
                if (

                    QMessageBox::question(
                        this,
                        "불러오기",
                        "현재 할 일과 저장하지 않은 변경 사항이 사라져요. 불러올까요?"
                    ) == QMessageBox::Yes

                ) {

                    // 기존 Storage::load() 사용
                    if (storage->load(tracker)) {

                        selected = 0;

                        refresh();

                        status(
                            "저장된 데이터를 불러왔어요."
                        );

                    } else {

                        status(
                            "불러오기에 실패했어요."
                        );
                    }
                }
            }
        );
        // 하루 넘기기 버튼
        connect(
            nextBtn,
            &QPushButton::clicked,
            this,

            [this] {

                if (

                    QMessageBox::question(
                        this,
                        "하루 넘기기",
                        "오늘의 기록을 마무리하고 다음 날로 넘어갈까요?"
                    ) == QMessageBox::Yes

                ) {

                    // 기존 Tracker::nextDay() 호출
                    // 연속 달성과 보너스 경험치 계산은
                    // 기존 코드가 담당한다.
                    auto result = q(
                        tracker.nextDay()
                    );

                    refresh();

                    status(
                        result.trimmed()
                    );
                }
            }
        );

        // 프로그램 시작 시 화면 갱신
        refresh();

        // 기존 저장 파일을 읽지 못했을 때
        // 복구 파일 사용 안내
        if (loadFailed) {

            status(
                "기존 저장 파일을 읽지 못했어요. "
                "원본은 유지하고 복구 파일에 저장합니다: "
                + savePath
            );
        }
    }
};
// main()

// 기존 콘솔 main() 대신 Qt GUI 프로그램 실행

// 기존 while / switch 메뉴는
// Qt 이벤트 루프와 버튼 이벤트로 대체된다.
int main(int argc, char** argv) {

    // Qt 애플리케이션 초기화
    QCoreApplication::setAttribute(Qt::AA_UseStyleSheetPropagationInWidgetStyles);
    QCoreApplication::setAttribute(Qt::AA_DontUseNativeDialogs);
    QApplication app(argc, argv);

    app.setOrganizationName("StudyPet");

    app.setApplicationName("StudyPet");

    // 운영체제별 디자인 차이를 줄이기 위한 스타일
    app.setStyle("Fusion");
    QPalette palette;
    palette.setColor(QPalette::Window, QColor("#191A23"));
    palette.setColor(QPalette::WindowText, QColor("#F0EDF5"));
    palette.setColor(QPalette::Base, QColor("#2B2D3B"));
    palette.setColor(QPalette::AlternateBase, QColor("#20212C"));
    palette.setColor(QPalette::Text, QColor("#F0EDF5"));
    palette.setColor(QPalette::Button, QColor("#2D2F3D"));
    palette.setColor(QPalette::ButtonText, QColor("#F0EDF5"));
    palette.setColor(QPalette::PlaceholderText, QColor("#9A9CAF"));
    palette.setColor(QPalette::Highlight, QColor("#5A5279"));
    palette.setColor(QPalette::HighlightedText, Qt::white);
    app.setPalette(palette);
    // 갈무리 픽셀 폰트를 앱 리소스에서 불러온다.
    const int fontId = QFontDatabase::addApplicationFont(
        ":/fonts/Galmuri11.ttf"
    );
    const QStringList families = fontId >= 0
        ? QFontDatabase::applicationFontFamilies(fontId)
        : QStringList();
    QFont f = app.font();
    if (!families.isEmpty()) {
        f.setFamily(families.first());
    } else {
        qWarning() << "Galmuri11 font could not be loaded.";
    }
    f.setPixelSize(14);
    f.setWeight(QFont::Normal);
    app.setFont(f);
    // QSS (Qt Style Sheet)

    // CSS와 비슷한 방식으로 GUI의 스타일을 지정한다.

    // 색상, 폰트, 테두리, 여백, 버튼 디자인을
    // 변경하려면 아래 코드만 수정하면 된다.
    app.setStyleSheet(QString::fromUtf8(R"QSS(

/* 모든 위젯에 같은 픽셀 폰트 적용 */
QWidget, QLabel, QPushButton, QLineEdit, QComboBox, QSpinBox,
QAbstractItemView, QListWidget, QDialog, QMessageBox, QToolTip {
    font-family: "%1";
    font-size: 14px;
    font-weight: normal;
}


/* 기본 색상 */
QWidget { color: #F0EDF5; background: #191A23; }
QWidget#mainWindow, QDialog, QMessageBox { background: #191A23; }
QFrame#card { background: #20212C; border: none; border-radius: 15px; }
QFrame#card[tone="blue"], QFrame#card[tone="green"], QFrame#card[tone="pink"] {
    background: transparent; border: none;
}
QLabel { background: transparent; border: none; }
QLabel[role="brand"] { font-size: 33px; font-weight: 400; color: #FFF2D1; }
QLabel[role="heading"] { font-size: 22px; font-weight: 400; }
QLabel[role="eyebrow"] { font-size: 14px; font-weight: 400; color: #C7C7D9; }
QLabel[role="metric"] { font-size: 22px; font-weight: 400; }
QFrame[tone="blue"] QLabel[role="metric"] { color: #A9B9F5; }
QFrame[tone="green"] QLabel[role="metric"] { color: #9FDEAC; }
QFrame[tone="pink"] QLabel[role="metric"] { color: #F4B1A8; }
QLabel[role="muted"] { font-size: 12px; color: #A4A5B7; }
QLabel[role="petname"] { font-size: 22px; font-weight: 400; color: #FFF2D1; }
QLabel[role="speech"] {
    background: #2C2D3A; color: #E7E0CE; border-radius: 12px; padding: 10px;
}
QLabel[role="notice"] { color: #B6B7C8; padding: 5px 0; }

/* 버튼 */
QPushButton {
    background: #2D2F3D; color: #E7E5EF; border: none;
    border-radius: 9px; padding: 10px 16px; font-weight: 400;
}
QPushButton:hover { background: #393C4D; }
QPushButton:pressed { background: #252734; }
QPushButton:focus { outline: none; border: 1px solid #B3A0F1; }
QPushButton[primary="true"] { background: #F6CF75; color: #332B24; }
QPushButton[primary="true"]:hover { background: #FFE19A; }
QPushButton[primary="true"]:pressed { background: #D9AE58; }
QPushButton[mint="true"] { background: #91D5A2; color: #22372A; }
QPushButton[mint="true"]:hover { background: #ACE7B9; }
QPushButton[mint="true"]:pressed { background: #73B987; }
QPushButton:disabled, QPushButton[primary="true"]:disabled, QPushButton[mint="true"]:disabled {
    background: #2A2B36; color: #747789; border: none;
}

/* 입력창과 선택 목록 */
QComboBox, QLineEdit, QSpinBox {
    background: #2B2D3B; color: #F0EDF5; border: 1px solid transparent;
    border-radius: 8px; padding: 8px 11px; min-height: 20px;
    selection-background-color: #5A5279; selection-color: #FFFFFF;
}
QComboBox { padding-right: 24px; }
QComboBox:focus, QLineEdit:focus, QSpinBox:focus { border-color: #A997DB; }
QComboBox QAbstractItemView {
    background: #2B2D3B; color: #F0EDF5;
    selection-background-color: #45445B; selection-color: #FFFFFF;
    border: 1px solid #45475A;
}
QListWidget { background: #20212C; border: none; padding: 2px; outline: 0; }
QListWidget::item {
    background: #282A37; border: none; border-radius: 9px;
    padding: 9px 10px; margin: 2px 0;
}
QListWidget::item:hover { background: #303241; }
QListWidget::item:selected { background: #3C3A50; color: #FFF2D1; }
QProgressBar { background: #343645; border: none; border-radius: 4px; }
QProgressBar::chunk { background: #F6CF75; border-radius: 4px; }
QScrollBar:vertical { background: transparent; width: 8px; margin: 0; }
QScrollBar::handle:vertical { background: #45475A; border-radius: 4px; min-height: 28px; }
QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }
QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical { background: transparent; }
)QSS").arg(f.family()));
    // 프로그램 실행
    // 메인 창 생성
    MainWindow w;

    // 메인 창 표시
    w.show();

    // Qt 이벤트 루프 실행
    return app.exec();
}