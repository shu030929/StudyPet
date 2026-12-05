// =====================================================================
// 모델 검증
//
// Qt 없이 Model.h의 기능을 테스트한다.
//
// 컴파일:
// c++ -std=c++17 model_test.cpp -o model_test
//
// 실행:
// ./model_test
// =====================================================================

#include "Model.h"

#include <cassert>
#include <cstdio>
#include <sstream>

int main() {

    // -------------------------------------------------
    // TEST 1. 세 종류의 펫 입양
    // -------------------------------------------------

    Tracker t;

    t.adoptPet(
        createPet("Cat", "모찌")
    );

    t.adoptPet(
        createPet("Dragon", "용")
    );

    t.adoptPet(
        createPet("Slime", "슬라임")
    );


    // -------------------------------------------------
    // TEST 2. 공부 보상 및 레벨 5 진화
    // -------------------------------------------------

    t.addTask(
        new StudyTask("공부", 250)
    );

    // 공부 250분 = 500 EXP
    assert(
        t.taskAt(0)->reward() == 500
    );

    // 레벨 5 진화 메시지 확인
    assert(
        t.completeTask(0, 0).find("진화")
        != string::npos
    );

    // 레벨 및 경험치 확인
    assert(
        t.petAt(0)->getLevel() == 5
        &&
        t.petAt(0)->getExp() == 0
    );

    // 진화 단계 확인
    assert(
        t.petAt(0)->stage() == 2
        &&
        t.petAt(0)->species() == "고양이"
    );

    // 활동 통계 확인
    assert(
        t.getCompletedCount() == 1
        &&
        t.getTotalMinutes() == 250
        &&
        t.pendingCount() == 0
    );


    // -------------------------------------------------
    // TEST 3. 중복 완료 및 잘못된 번호 예외 처리
    // -------------------------------------------------

    try {

        t.completeTask(0, 0);

        assert(false);

    } catch (const logic_error&) {
        // 중복 완료 예외가 정상 발생
    }

    try {

        t.completeTask(-1, 0);

        assert(false);

    } catch (const out_of_range&) {
        // 잘못된 번호 예외가 정상 발생
    }


    // -------------------------------------------------
    // TEST 4. 다음 날 및 연속 달성
    // -------------------------------------------------

    t.nextDay();

    assert(
        t.getDay() == 2
        &&
        t.getStreak() == 1
        &&
        t.taskCount() == 0
    );


    // -------------------------------------------------
    // TEST 5. 운동 보상
    // -------------------------------------------------

    t.addTask(
        new ExerciseTask("운동", 20)
    );

    // 운동 20분 = 60 EXP
    assert(
        t.taskAt(0)->reward() == 60
    );

    t.completeTask(0, 1);

    t.nextDay();

    assert(
        t.getStreak() == 2
    );


    // -------------------------------------------------
    // TEST 6. 독서 보상
    // -------------------------------------------------

    t.addTask(
        new ReadingTask("독서", 40)
    );

    // 독서 40분 + 보너스 10 = 50 EXP
    assert(
        t.taskAt(0)->reward() == 50
    );

    t.completeTask(0, 2);

    t.nextDay();

    assert(
        t.getStreak() == 3
    );


    // -------------------------------------------------
    // TEST 7. 연속 달성 보너스
    // -------------------------------------------------

    // 연속 3일 달성으로 모든 펫에게 15 EXP 지급
    assert(
        t.petAt(0)->getExp() == 15
        &&
        t.petAt(1)->getExp() == 25
        &&
        t.petAt(2)->getExp() == 15
    );


    // -------------------------------------------------
    // TEST 8. 펫 순위
    // -------------------------------------------------

    assert(
        t.rankedPets()[0] == t.petAt(0)
    );


    // -------------------------------------------------
    // TEST 9. 연속 달성 초기화
    // -------------------------------------------------

    t.nextDay();

    assert(
        t.getStreak() == 0
    );

    t.addTask(
        new StudyTask("미완료", 10)
    );


    // -------------------------------------------------
    // TEST 10. 기존 파일 저장 형식 검증
    // -------------------------------------------------

    Storage s("test_pets_original.txt");

    assert(s.save(t));

    std::ifstream in(
        "test_pets_original.txt"
    );

    std::string line;

    // DAY 형식 검증
    std::getline(in, line);

    assert(
        line == "DAY 5 0 310 3"
    );

    // PET 형식 검증
    std::getline(in, line);

    assert(
        line == "PET Cat 모찌 5 15"
    );

    in.close();


    // -------------------------------------------------
    // TEST 11. 저장 데이터 복원
    // -------------------------------------------------

    Tracker copy;

    assert(s.load(copy));

    assert(
        copy.petCount() == 3
        &&
        copy.taskCount() == 0
        &&
        copy.getDay() == 5
    );

    assert(
        copy.petAt(0)->getName() == "모찌"
        &&
        copy.petAt(0)->getExp() == 15
    );

    assert(
        copy.getTotalMinutes() == 310
        &&
        copy.getCompletedCount() == 3
    );


    // -------------------------------------------------
    // TEST 12. 레벨 10 진화
    // -------------------------------------------------

    copy.addTask(
        new StudyTask("추가", 875)
    );

    copy.completeTask(0, 0);

    assert(
        copy.petAt(0)->getLevel() == 10
        &&
        copy.petAt(0)->species() == "호랑이"
    );


    // 테스트용 저장 파일 삭제
    std::remove(
        "test_pets_original.txt"
    );

    cout << "All original-model tests passed.\n";
}