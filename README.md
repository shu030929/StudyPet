
<div align="center">
  <img width="340*2" height="256*2" alt="hs" src="https://github.com/user-attachments/assets/949737d0-ebb8-48ba-9118-5a0946ccdb26" />
  <p>2026 Object-Oriented Programming · Class 02 · Team 5</p>
  <a href="#about">About</a> · <a href="#features">Features</a> · <a href="#getting-started">Getting Started</a> · <a href="#architecture">Architecture</a>
</div>

## About

**StudyPet**은 일상적인 할 일 관리에 펫 육성 요소를 더한 데스크톱 애플리케이션입니다. 공부, 운동, 독서 등의 활동을 완료하면 선택한 펫에게 경험치가 지급되고, 레벨에 따라 펫의 외형이 변화합니다.

기존 콘솔 기반 C++ 프로그램의 객체지향 구조를 유지하면서 Qt Widgets 기반 GUI를 연결했습니다. 일상적인 활동을 조금 더 재미있게 만들고, 수업에서 배운 객체지향 프로그래밍 개념을 실제 프로그램에 적용하는 것이 프로젝트의 목표입니다.



## Features

| Feature | Description |
| :--- | :--- |
| 🐾 Pet Adoption | Cat, Dragon, Slime 입양 및 펫 선택 |
| 📝 Daily Tasks | 공부, 운동, 독서 활동 등록 및 완료 |
| ✨ Pet Evolution | 경험치 획득, 레벨업, 성장 단계별 외형 변화 |
| 🔥 Daily Streak | 연속 활동 기록 및 3일 이상 달성 시 보너스 |
| 🏆 Pet Ranking | 레벨과 경험치를 기준으로 펫 순위 표시 |
| 💾 Save & Load | 로컬 파일을 이용한 성장 기록 저장 및 복원 |
| 🌙 Pixel Art GUI | 24×24 픽셀 캐릭터, 애니메이션, Galmuri11 폰트 |

### EXP System

| Activity | Reward | Example |
| :--- | :--- | :--- |
| Study | minutes × 2 | 30 min → 60 EXP |
| Exercise | minutes × 3 | 20 min → 60 EXP |
| Reading | minutes + 10 | 40 min → 50 EXP |

다음 레벨에 필요한 경험치는 `현재 레벨 × 50`입니다. 남은 EXP는 유지되며 한 번의 활동으로 여러 레벨이 오를 수 있습니다. 연속 달성 3일 이상부터 모든 펫에게 `streak × 5` EXP가 지급됩니다.

### Evolution

| Pet | Lv. 1–4 | Lv. 5–9 | Lv. 10+ |
| :---: | :---: | :---: | :---: |
| Cat | Kitten | Cat | Tiger |
| Dragon | Baby Dragon | Young Dragon | Ancient Dragon |
| Slime | Slime | King Slime | Slime God |

## Getting Started

### Requirements

- C++17 compiler (macOS: Xcode Command Line Tools)
- Qt 6 Widgets
- CMake 3.16 or later
- Homebrew (for the commands below)

### Build & Run — macOS

```bash
brew install qt cmake
git clone https://github.com/shu030929/StudyPet.git
cd StudyPet
cmake -S . -B build -DCMAKE_PREFIX_PATH="$(brew --prefix qt)"
cmake --build build
open build/StudyPet.app
```

소스 수정 후에는 실행 중인 앱을 종료하고 다음 명령어를 실행합니다.

```bash
cmake --build build && open build/StudyPet.app
```

### Model Tests

Qt 없이 핵심 로직을 테스트할 수 있습니다.

```bash
c++ -std=c++17 model_test.cpp -o /tmp/studypet_model_test
/tmp/studypet_model_test
```

검증 항목: 펫 입양, 활동별 보상, 성장 및 진화, 예외 처리, 연속 달성, 순위, 저장 및 불러오기.

## Architecture

GUI는 경험치나 레벨을 직접 계산하지 않습니다. `MainWindow`가 `Tracker`의 함수를 호출하고, 변경된 모델 상태를 `refresh()`로 화면에 반영합니다.

```mermaid
flowchart LR
    U[User] --> G[MainWindow]
    G --> T[Tracker]
    T --> P[Pet]
    T --> A[Task]
    G --> S[Storage]
    S -. save / load .-> T
    G --> R[PetArt]
    R -. reads .-> P
```

| Class | Responsibility |
| :--- | :--- |
| `Pet` | 펫의 추상 클래스, EXP 및 레벨업 |
| `Cat`, `Dragon`, `Slime` | 펫별 특성 및 진화 |
| `Task` | 활동의 추상 클래스 |
| `StudyTask`, `ExerciseTask`, `ReadingTask` | 활동별 보상 계산 |
| `Tracker` | 펫, 할 일, 일별 기록 및 순위 관리 |
| `Storage` | 로컬 파일 저장 및 불러오기 |
| `MainWindow` | GUI 이벤트 및 모델 연동 |
| `PetArt` | 픽셀 캐릭터 렌더링 및 애니메이션 |

**OOP Concepts:** Abstraction · Inheritance · Polymorphism · Encapsulation · Operator Overloading · Composition · Exception Handling

## Project Structure

```text
StudyPet/
├── main.cpp            # Qt GUI, events, pixel art
├── Model.h             # Core object-oriented logic
├── model_test.cpp      # Model tests
├── CMakeLists.txt      # Build configuration
├── resources.qrc       # Qt resource file
├── fonts/
│   ├── Galmuri11.ttf
│   └── OFL.md
├── docs/               # README banner and preview
├── .gitignore
└── README.md
```

## Development Guide

| What to change | Where |
| :--- | :--- |
| 경험치, 진화 조건, 활동 보상 | `Model.h` |
| 캐릭터 색상 및 외형 | `colorFor()`, `spriteFor()` |
| 배경 및 캐릭터 렌더링 | `paintEvent()` |
| 화면 레이아웃 | `MainWindow()` |
| 색상, 버튼, 폰트 | Qt Style Sheets (QSS) |

**Storage limitation:** 펫 정보와 누적 활동 통계는 저장되지만, 할 일 목록과 당일 완료 여부(`doneToday`)는 저장되지 않습니다. 앱을 정상적으로 종료할 때도 저장을 시도합니다.

## Team & Credits

- Team 5 · Object-Oriented Programming, 2026
- 류수정 · 안상윤
- Core C++ model and OOP design: team project
- Qt GUI and visual design: AI-assisted development
- Pixel font: [Galmuri11 by Quiple](https://github.com/quiple/galmuri) · [SIL Open Font License](fonts/OFL.md)

---

<div align="center">
  <p><b>Small steps. Happy pets.</b></p>
  <sub>StudyPet · Grow a little together, every day.</sub>
</div>
