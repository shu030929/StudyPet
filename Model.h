// 상윤이가 작성한 기존 코드에 
// GUI 데이터조회하는 함수추가!! 기존 경험치 및 성장 로직은 유지했어
#pragma once  

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <stdexcept>
#include <limits>
#include <cstdlib>

using namespace std;

// =====================================================================
// Pet : 모든 펫의 부모 클래스 (추상 클래스)
// Cat, Dragon, Slime 클래스가 상속받는다.
// =====================================================================

class Pet {
protected:
    string name;
    int level;
    int exp;

public:
    Pet(const string& n, int lv = 1, int e = 0)
        : name(n), level(lv), exp(e) {}

    // 가상 소멸자
    virtual ~Pet() {}

    // 순수 가상 함수
    virtual string kind() const = 0;
    virtual string species() const = 0;
    virtual string speak() const = 0;
    virtual string evolve() const = 0;

    // 현재 레벨에 따른 진화 단계
    // 1~4 : 1단계
    // 5~9 : 2단계
    // 10 이상 : 3단계
    int stage() const {
        return level >= 10 ? 3 : (level >= 5 ? 2 : 1);
    }

    // 다음 레벨까지 필요한 경험치
    int expToNext() const {
        return level * 50;
    }

    string getName() const { return name; }
    int getLevel() const { return level; }
    int getExp() const { return exp; }

    // 경험치 추가 및 레벨업 처리
    string addExp(int amount) {
        string msg = name + " 경험치 +"
                   + to_string(amount) + "\n";

        exp += amount;

        // 한 번에 여러 레벨이 오르는 경우도 처리
        while (exp >= expToNext()) {
            exp -= expToNext();
            ++level;

            msg += "  레벨 업! " + name
                 + " Lv." + to_string(level) + "\n";

            // 레벨 5, 10에서 진화
            if (level == 5 || level == 10)
                msg += "  " + evolve() + "\n";
        }

        return msg;
    }

    // 연산자 오버로딩
    // 레벨이 같으면 경험치로 비교
    bool operator<(const Pet& other) const {
        if (level != other.level)
            return level < other.level;

        return exp < other.exp;
    }

    // 출력 연산자 오버로딩
    friend ostream& operator<<(ostream& out, const Pet& p) {
        out << "[" << p.kind() << "] "
            << p.name << " (" << p.species() << ")  Lv."
            << p.level << "  EXP "
            << p.exp << "/" << p.expToNext();

        return out;
    }
};

// 펫 순위 정렬에 사용하는 기존 비교 함수
bool higherFirst(const Pet* a, const Pet* b) {
    return *b < *a;
}


// =====================================================================
// Cat / Dragon / Slime
// Pet 클래스를 상속하는 자식 클래스
// =====================================================================

class Cat : public Pet {
public:
    Cat(const string& n, int lv = 1, int e = 0)
        : Pet(n, lv, e) {}

    string kind() const override {
        return "Cat";
    }

    string species() const override {
        switch (stage()) {
            case 1: return "아기 고양이";
            case 2: return "고양이";
            default: return "호랑이";
        }
    }

    string speak() const override {
        return "야옹~ 오늘도 공부했어?";
    }

    string evolve() const override {
        return name + "의 털이 반짝이며 '"
             + species() + "'(으)로 진화했어요!";
    }
};


class Dragon : public Pet {
public:
    Dragon(const string& n, int lv = 1, int e = 0)
        : Pet(n, lv, e) {}

    string kind() const override {
        return "Dragon";
    }

    string species() const override {
        switch (stage()) {
            case 1: return "아기 용";
            case 2: return "청년 용";
            default: return "고대 용";
        }
    }

    string speak() const override {
        return "크앙! 불꽃 같은 집중력을 보여줘!";
    }

    string evolve() const override {
        return name + "의 날개가 커지며 '"
             + species() + "'(으)로 진화했어요!";
    }
};


class Slime : public Pet {
public:
    Slime(const string& n, int lv = 1, int e = 0)
        : Pet(n, lv, e) {}

    string kind() const override {
        return "Slime";
    }

    string species() const override {
        switch (stage()) {
            case 1: return "슬라임";
            case 2: return "킹 슬라임";
            default: return "슬라임 신";
        }
    }

    string speak() const override {
        return "말랑말랑~ 조금만 더 해보자!";
    }

    string evolve() const override {
        return name + "의 몸이 부풀어 오르며 '"
             + species() + "'(으)로 진화했어요!";
    }
};


// 기존 팩토리 함수
// 펫 종류에 따라 해당 객체를 생성한다.
Pet* createPet(
    const string& kind,
    const string& name,
    int level = 1,
    int exp = 0
) {
    if (kind == "Cat")
        return new Cat(name, level, exp);

    if (kind == "Dragon")
        return new Dragon(name, level, exp);

    if (kind == "Slime")
        return new Slime(name, level, exp);

    return nullptr;
}


// =====================================================================
// Task : 모든 할 일의 부모 클래스
// =====================================================================

class Task {
protected:
    string title;
    int minutes;
    bool done;

public:
    Task(const string& t, int m)
        : title(t), minutes(m), done(false) {

        // 기존 예외 처리
        if (m <= 0)
            throw invalid_argument(
                "시간은 1분 이상이어야 해요."
            );
    }

    virtual ~Task() {}

    virtual int reward() const = 0;
    virtual string category() const = 0;

    // gui
    // 할 일 목록에 제목을 표시하기 위한 getter
    // 기존 데이터는 변경하지 않는다.
    string getTitle() const {
        return title;
    }

    int getMinutes() const { return minutes; }
    bool isDone() const { return done; }
    void markDone() { done = true; }

    string describe() const {
        return "[" + category() + "] "
             + title + " ("
             + to_string(minutes) + "분, +"
             + to_string(reward()) + " EXP)"
             + (done ? " (완료)" : "");
    }
};


// 공부 : 분당 2 EXP
class StudyTask : public Task {
public:
    StudyTask(const string& t, int m)
        : Task(t, m) {}

    int reward() const override {
        return minutes * 2;
    }

    string category() const override {
        return "공부";
    }
};


// 운동 : 분당 3 EXP
class ExerciseTask : public Task {
public:
    ExerciseTask(const string& t, int m)
        : Task(t, m) {}

    int reward() const override {
        return minutes * 3;
    }

    string category() const override {
        return "운동";
    }
};


// 독서 : 분당 1 EXP + 보너스 10
class ReadingTask : public Task {
public:
    ReadingTask(const string& t, int m)
        : Task(t, m) {}

    int reward() const override {
        return minutes + 10;
    }

    string category() const override {
        return "독서";
    }
};


// =====================================================================
// Tracker : 펫과 할 일을 전체적으로 관리
// =====================================================================

class Storage;

class Tracker {
private:
    vector<Pet*> pets;
    vector<Task*> tasks;

    int day;
    int streak;
    bool doneToday;
    int totalMinutes;
    int completedCount;

    // Storage가 private 데이터에 접근할 수 있게 한다.
    friend class Storage;

    // 모든 객체의 메모리 해제
    void clear() {
        for (size_t i = 0; i < pets.size(); i++)
            delete pets[i];

        for (size_t i = 0; i < tasks.size(); i++)
            delete tasks[i];

        pets.clear();
        tasks.clear();
    }

public:
    Tracker()
        : day(1),
          streak(0),
          doneToday(false),
          totalMinutes(0),
          completedCount(0) {}

    // 객체 복사 방지
    Tracker(const Tracker&) = delete;
    Tracker& operator=(const Tracker&) = delete;

    ~Tracker() {
        clear();
    }

    // 기존 getter
    int getDay() const { return day; }
    int getStreak() const { return streak; }
    int petCount() const { return (int)pets.size(); }
    int taskCount() const { return (int)tasks.size(); }


    // =====================================================
    // GUI부분 : 화면 표시를 위한 읽기 전용 접근 함수
    // =====================================================

    // 미완료 할 일의 개수
    // 메인 화면의 TODO 카드에서 사용
    int pendingCount() const {
        int count = 0;

        for (const Task* t : tasks) {
            if (!t->isDone())
                ++count;
        }

        return count;
    }

    // 현재 선택된 펫 객체 조회
    const Pet* petAt(int i) const {
        return i >= 0 && i < petCount()
            ? pets[i] : nullptr;
    }

    // 현재 선택된 할 일 객체 조회
    const Task* taskAt(int i) const {
        return i >= 0 && i < taskCount()
            ? tasks[i] : nullptr;
    }

    // GUI 순위 화면에 표시할 정렬된 펫 목록
    // 원본 벡터의 순서는 변경하지 않는다.
    // 친구의 higherFirst() 비교 함수를 사용한다.
    vector<const Pet*> rankedPets() const {
        vector<const Pet*> sorted(
            pets.begin(),
            pets.end()
        );

        sort(
            sorted.begin(),
            sorted.end(),
            higherFirst
        );

        return sorted;
    }

    // 전체 완료한 할 일 개수 조회
    int getCompletedCount() const {
        return completedCount;
    }

    // 전체 활동 시간 조회
    int getTotalMinutes() const {
        return totalMinutes;
    }


    // 펫 입양
    void adoptPet(Pet* p) {
        pets.push_back(p);
    }

    // 할 일 추가
    void addTask(Task* t) {
        tasks.push_back(t);
    }

    // 할 일 완료 및 경험치 지급
    string completeTask(int taskIdx, int petIdx) {
        if (taskIdx < 0 || taskIdx >= (int)tasks.size())
            throw out_of_range("없는 할 일 번호예요.");

        if (petIdx < 0 || petIdx >= (int)pets.size())
            throw out_of_range("없는 펫 번호예요.");

        Task* t = tasks[taskIdx];

        if (t->isDone())
            throw logic_error("이미 완료한 할 일이에요.");

        t->markDone();

        doneToday = true;
        totalMinutes += t->getMinutes();

        ++completedCount;

        // 각 Task의 reward()에 따라 경험치를 지급
        return pets[petIdx]->addExp(t->reward());
    }

    // 기존 콘솔 펫 목록 출력
    // GUI에서는 petAt()을 이용해 화면에 출력
    void showPets() const {
        if (pets.empty()) {
            cout << "아직 펫이 없어요. "
                 << "1번 메뉴로 입양해 보세요.\n";
            return;
        }

        for (size_t i = 0; i < pets.size(); i++) {
            cout << i + 1 << ". " << *pets[i] << "\n";
            cout << "     \"" << pets[i]->speak() << "\"\n";
        }
    }

    // 기존 콘솔 할 일 목록 출력
    void showTasks() const {
        if (tasks.empty()) {
            cout << "등록된 할 일이 없어요. "
                 << "2번 메뉴로 추가해 보세요.\n";
            return;
        }

        for (size_t i = 0; i < tasks.size(); i++)
            cout << i + 1 << ". "
                 << tasks[i]->describe() << "\n";
    }

    // 기존 콘솔 순위 출력
    void ranking() const {
        if (pets.empty()) {
            cout << "순위를 매길 펫이 없어요.\n";
            return;
        }

        vector<Pet*> sorted = pets;

        sort(
            sorted.begin(),
            sorted.end(),
            higherFirst
        );

        for (size_t i = 0; i < sorted.size(); i++)
            cout << i + 1 << "위  "
                 << *sorted[i] << "\n";
    }

    // 다음 날로 넘어가기
    string nextDay() {
        string msg;

        if (doneToday) {
            ++streak;
            msg += to_string(streak)
                 + "일 연속 달성!\n";
        } else {
            if (streak > 0)
                msg += "오늘 한 일이 없어서 "
                       "연속 기록이 끊겼어요.\n";

            streak = 0;
        }

        // 3일 이상 연속 달성 보너스
        if (streak >= 3) {
            msg += "연속 보너스!\n";

            for (size_t i = 0; i < pets.size(); i++)
                msg += pets[i]->addExp(streak * 5);
        }

        ++day;

        doneToday = false;

        // 완료한 할 일 삭제
        vector<Task*> remain;

        for (size_t i = 0; i < tasks.size(); i++) {
            if (tasks[i]->isDone())
                delete tasks[i];
            else
                remain.push_back(tasks[i]);
        }

        tasks = remain;

        msg += to_string(day)
             + "일째가 시작됐어요.\n";

        return msg;
    }

    // 기존 통계 출력
    string stats() const {
        return "날짜: " + to_string(day)
             + "일째 / 연속 " + to_string(streak)
             + "일\n"
             + "완료한 할 일: "
             + to_string(completedCount)
             + "개 (총 " + to_string(totalMinutes)
             + "분)\n"
             + "펫: " + to_string(pets.size())
             + "마리\n";
    }
};


// =====================================================================
// Storage : 파일 저장 및 불러오기
// =====================================================================

class Storage {
private:
    string filename;

public:
    Storage(const string& f)
        : filename(f) {}

    // 기존 저장 함수
    bool save(const Tracker& t) const {
        ofstream out(filename.c_str());

        if (!out)
            return false;

        out << "DAY "
            << t.day << " "
            << t.streak << " "
            << t.totalMinutes << " "
            << t.completedCount << "\n";

        for (size_t i = 0; i < t.pets.size(); i++) {
            out << "PET "
                << t.pets[i]->kind() << " "
                << t.pets[i]->getName() << " "
                << t.pets[i]->getLevel() << " "
                << t.pets[i]->getExp() << "\n";
        }

        return true;
    }

    // 기존 불러오기 함수
    bool load(Tracker& t) const {
        ifstream in(filename.c_str());

        if (!in)
            return false;

        t.clear();
        t.doneToday = false;
        string tag;

        while (in >> tag) {
            if (tag == "DAY") {
                in >> t.day
                   >> t.streak
                   >> t.totalMinutes
                   >> t.completedCount;

            } else if (tag == "PET") {
                string kind, name;
                int level, exp;

                in >> kind >> name >> level >> exp;

                Pet* p = createPet(
                    kind, name, level, exp
                );

                if (p != nullptr)
                    t.pets.push_back(p);
            }
        }

        return true;
    }
};
