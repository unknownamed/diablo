# Diablo · 창원을 배경으로 한 텍스트 RPG

플레이어가 직업을 고르고, 캠프에서 장비와 능력치를 확인하고, 퀘스트를 따라 전투하는 C 콘솔 RPG입니다. 고급자료구조 10팀은 창원의 하수구, 시청 로터리와 누비자를 이야기와 몬스터의 소재로 썼습니다.

새 게임을 시작하면 도입부의 이야기가 출력되고 캐릭터를 선택합니다. 첫 퀘스트를 마치면 다음 구간이 열립니다. 이야기·장비·퀘스트를 외부 파일에서 읽으므로 실행할 때 소스와 데이터의 위치가 중요합니다.

<img src="docs/demo/walkthrough.gif" width="700" alt="Ubuntu에서 직접 빌드하고 조작한 터미널 · 새 게임, 도입부, 직업 선택과 능력치">

[시연 영상 재생 · MP4](https://cdn.jsdelivr.net/gh/unknownamed/diablo@ab56d9c3a0793ce1f6b42afe37fbdf50d8f3a967/docs/demo/walkthrough.mp4) · Ubuntu에서 직접 빌드하고 조작한 터미널 · 새 게임, 도입부, 직업 선택과 능력치

## 게임에서 확인할 수 있는 것

| 장면 | 게임의 처리 |
| --- | --- |
| 퀘스트를 시작합니다. | 데이터 파일에서 이야기와 적을 읽고 전투를 진행합니다. |
| 보스를 쓰러뜨립니다. | 다음 퀘스트가 열리고, 완료한 보스전의 재도전을 제한합니다. |
| 캠프에서 포션을 삽니다. | 보유 한도를 넘어 골드만 소모하던 상황을 막습니다. |

황대겸은 팀 과제에서 퀘스트와 입력 처리 개선에 참여했습니다. [작성자별 커밋 기록](https://github.com/Gongdang0314/diablo/commits/main/?author=unknownamed) · [게임 코드](project02-diablo/Diablo-m-test.c) · [첫 퀘스트 데이터](project02-diablo/QUEST1_1.DAT)

## 퀘스트 선택에서 전투 데이터까지

캠프에서 퀘스트 메뉴를 열면 화면에는 여러 장의 퀘스트가 한꺼번에 보이지만, 선택할 수 있는 범위는 캐릭터의 진행 상태에 따라 달라집니다. 메뉴가 표시하는 선택 범위의 끝값은 `user.wh`입니다. 그래서 새 캐릭터와 진행 중인 캐릭터가 같은 메뉴를 열어도 시작할 수 있는 전투가 다릅니다.

첫 장의 첫 퀘스트는 `QUEST1_1.DAT`에 따로 들어 있습니다. 캠프 메뉴와 진행 조건은 C 소스에서, 해당 전투의 데이터는 장·번호에 대응하는 파일에서 읽을 수 있습니다. 실행할 때 데이터 파일이 함께 있는 디렉터리를 기준으로 삼는 이유입니다. [캠프·전투와 진행 상태](project02-diablo/Diablo-m-test.c) · [첫 번째 퀘스트 데이터](project02-diablo/QUEST1_1.DAT)

시연은 새 게임의 도입부, 직업 선택, 초기 능력치까지 담았습니다. 뒤쪽 퀘스트 해금과 포션 보유 한도는 아래 구현 사례에 해당합니다. 첫 장면에서 관찰한 내용과 이후 플레이 조건을 구분해 읽을 수 있습니다.

## 실행

Linux와 macOS에서는 저장소 루트에서 아래 명령을 사용합니다. 게임 데이터를 찾을 수 있도록 소스와 데이터가 함께 있는 폴더에서 실행합니다. `make`는 현재 환경에서 `build/diablo`를 만들고, `make run`은 이 파일을 사용합니다. Windows에서도 WSL의 Ubuntu에서 같은 명령을 사용할 수 있습니다.

```sh
cd project02-diablo
make
make run
```

[팀 원본 저장소](https://github.com/Gongdang0314/diablo) · [기존 팀 README](https://github.com/unknownamed/diablo/blob/d65deb2e950fbba53cb83ac479bcddc3763e12c5/README.md)
