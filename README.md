# Diablo · 창원을 배경으로 한 텍스트 RPG

직업을 고르고, 캠프에서 장비를 갖추고, 퀘스트를 골라 전투하는 C 콘솔 RPG입니다. 이야기는 창원의 하수구에서 시작하며, 시청 로터리의 장군 동상, 누비자 같은 지역 소재와 주변 동물을 몬스터로 썼습니다. 스토리는 `.DAT` 텍스트 파일로 따로 두어 소스를 고치지 않고 바꿀 수 있습니다.

<img src="docs/demo/walkthrough.gif" width="700" alt="터미널에서 새 게임을 시작해 직업 선택, 포션 구매, 첫 전투와 캠프 복귀까지 진행하는 시연">

[시연 영상 재생 · MP4](https://cdn.jsdelivr.net/gh/unknownamed/diablo@ab56d9c3a0793ce1f6b42afe37fbdf50d8f3a967/docs/demo/walkthrough.mp4)

WSL Ubuntu 24.04에서 `make`로 빌드해 새 게임을 시작하고, 직업 선택, 포션 구매, 첫 퀘스트 전투(공격·포션·마법)와 캠프 복귀까지 진행한 화면입니다. 도입부 글자 출력은 영상에서 빠르게 줄였습니다.

```text
          ━━━━━━━━━ Camp ━━━━━━━━

                    1. Condition
                    2. Item Store
                    3. Weapon Store
                    4. Armor Store
                    5. Battle Quest
                    6. Save
                    7. Exit
   Please Insert Number:

Select Quest Number(1~ 1):

                               ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
   1.Melee Attack              ┃   Name:       Amazon        Skel_Hasu    ┃
   2.Magic                     ┃   Lev :     1                1           ┃
   3.Eat potion                ┃   H  P:   44/  44          16/  16       ┃
   4.Run Away                  ┃   M  P:   11/  11           7/   7       ┃
                               ┃   Att :   11~  15           2~   6       ┃
                               ┃   Def :     0                0           ┃
                               ┃   EXP :    103               2           ┃
                               ┃   Gold:                      5           ┃
                               ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
Battle Order(1~4): 1         Leave Monster: 29

         당신은 Skel_Hasu에게 물리적인 힘으로 15만큼의 충격을 가합니다....
```

`C` · `GCC` · `Make`

| 항목 | 내용 |
| --- | --- |
| 기간 | 2025년 11월 |
| 형태 | 수업 팀 과제 (고급자료구조 10팀) |
| 맡은 부분 | 스토리 파일 일부, 입력 처리와 재귀 호출 오류 수정 |

## 주요 기능

- 직업(Amazon, Sorceress, Necromancer)을 고르고 캠프에서 상태 확인, 아이템·무기·방어구 상점, 퀘스트, 저장을 이용합니다.
- 퀘스트는 4장으로 나뉘며, 클리어하면 도전할 수 있는 범위가 넓어집니다. 위 화면의 `(1~ 1)`이 새 캐릭터가 고를 수 있는 범위입니다.
- 보스는 한 번 클리어하면 다시 도전할 수 없습니다.
- 전투는 물리 공격, 마법, 포션, 도망을 고를 수 있습니다.
- 포션을 20개 넘게 살 수 없게 막아 골드가 낭비되지 않게 했습니다.
- Windows와 Linux/macOS에서 같은 소스로 컴파일됩니다.

## 내가 한 일

제공된 기본 코드를 고쳐 전투 입력과 재귀 호출 문제를 해결하고, 스토리 파일과 README를 작성했습니다. 아래 링크는 원본 팀 저장소의 커밋입니다. 전체 목록은 [작성자별 커밋 기록](https://github.com/Gongdang0314/diablo/commits/main/?author=unknownamed)에서 볼 수 있습니다.

| 작업 | 커밋 |
| --- | --- |
| 3장 퀘스트 스토리 파일 `QUEST3_1`~`QUEST3_3.DAT` 추가 | [acd96d7](https://github.com/Gongdang0314/diablo/commit/acd96d7) |
| 도입부의 `scanf` 입력 확인 과정에서 나던 세그먼테이션 오류 수정 | [0b23002](https://github.com/Gongdang0314/diablo/commit/0b23002) |
| 입력 버퍼에 개행 문자가 남아 대기가 건너뛰어지던 문제 수정 | [d7b64e3](https://github.com/Gongdang0314/diablo/commit/d7b64e3) |
| 몬스터에게 죽는 정상 종료를 `exit(0)`으로 변경 | [2533f93](https://github.com/Gongdang0314/diablo/commit/2533f93) |
| 공격력 범위와 화면에 표시되는 값이 일치하도록 난수 범위 수정 | [fb05d8b](https://github.com/Gongdang0314/diablo/commit/fb05d8b) |
| `Mg()`와 `set()`이 서로를 호출하며 스택이 넘치던 재귀를 반복문으로 변경 | [9052f32](https://github.com/Gongdang0314/diablo/commit/9052f32) |
| 구현되지 않았던 도망 기능 추가 | [a92f6d2](https://github.com/Gongdang0314/diablo/commit/a92f6d2) |
| 팀 README 작성 | [aba6d69](https://github.com/Gongdang0314/diablo/commit/aba6d69) |

## 실행 방법

데이터 파일을 현재 폴더에서 읽으므로 `project02-diablo` 안에서 실행합니다. 위 명령은 WSL Ubuntu 24.04(GCC 13.3)에서 확인했습니다.

```sh
cd project02-diablo
make
make run
```

`make`는 `build/diablo`를 만듭니다. Windows(MinGW)에서는 팀 README의 안내대로 `gcc -o diablo.exe Diablo-m-test.c -lm`으로 컴파일합니다.

## 구조

```text
diablo/
├── project02-diablo/
│   ├── Diablo-m-test.c     캠프, 전투, 상점, 저장 등 게임 전체
│   ├── Makefile
│   ├── QUEST1_1.DAT ...    퀘스트별 스토리 (4장, 21개)
│   ├── OPENING.QWE         도입부 스토리
│   ├── *MAGIC.DAT          직업별 마법
│   └── WEAPON.QWE, DEFENCE.QWE   상점 장비
├── project_description - diablo.pdf   과제 설명서
└── docs/demo/              시연 영상과 GIF
```

## 참고

- 원본 팀 저장소: [Gongdang0314/diablo](https://github.com/Gongdang0314/diablo)
- 팀이 작성한 원래 README: [보기](https://github.com/unknownamed/diablo/blob/d65deb2e950fbba53cb83ac479bcddc3763e12c5/README.md)
