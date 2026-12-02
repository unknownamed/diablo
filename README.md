# Diablo · 창원을 배경으로 한 텍스트 RPG

플레이어가 직업을 고르고, 캠프에서 장비와 능력치를 확인하고, 퀘스트를 따라 전투하는 C 콘솔 RPG입니다. 고급자료구조 10팀은 창원의 하수구, 시청 로터리와 누비자를 이야기와 몬스터의 소재로 썼습니다.

새 게임을 시작하면 도입부의 이야기가 출력되고 캐릭터를 선택합니다. 첫 퀘스트를 마치면 다음 구간이 열립니다. 이야기·장비·퀘스트를 외부 파일에서 읽으므로 실행할 때 소스와 데이터의 위치가 중요합니다.

<a href="https://cdn.jsdelivr.net/gh/unknownamed/diablo@ab56d9c3a0793ce1f6b42afe37fbdf50d8f3a967/docs/demo/walkthrough.mp4"><img src="docs/demo/walkthrough.gif" width="700" alt="Ubuntu에서 직접 빌드하고 조작한 터미널 · 새 게임, 도입부, 직업 선택과 능력치"></a>

[시연 영상 재생 · MP4](https://cdn.jsdelivr.net/gh/unknownamed/diablo@ab56d9c3a0793ce1f6b42afe37fbdf50d8f3a967/docs/demo/walkthrough.mp4) · Ubuntu에서 직접 빌드하고 조작한 터미널 · 새 게임, 도입부, 직업 선택과 능력치

## 게임에서 확인할 수 있는 것

| 장면 | 게임의 처리 |
| --- | --- |
| 퀘스트를 시작합니다. | 데이터 파일에서 이야기와 적을 읽고 전투를 진행합니다. |
| 보스를 쓰러뜨립니다. | 다음 퀘스트가 열리고, 완료한 보스전의 재도전을 제한합니다. |
| 캠프에서 포션을 삽니다. | 보유 한도를 넘어 골드만 소모하던 상황을 막습니다. |

황대겸은 팀 과제에서 퀘스트와 입력 처리 개선에 참여했습니다. [작성자별 커밋 기록](https://github.com/Gongdang0314/diablo/commits/main/?author=unknownamed) · [게임 코드](project02-diablo/Diablo-m-test.c) · [첫 퀘스트 데이터](project02-diablo/QUEST1_1.DAT)

## 실행

Linux와 macOS에서는 저장소 루트에서 아래 명령을 사용합니다. 게임 데이터를 찾을 수 있도록 소스와 데이터가 함께 있는 폴더에서 실행합니다. `make`는 현재 환경에서 `build/diablo`를 만들고, `make run`은 이 파일을 사용합니다. Windows에서도 WSL의 Ubuntu에서 같은 명령을 사용할 수 있습니다.

```sh
cd project02-diablo
make
make run
```

[팀 원본 저장소](https://github.com/Gongdang0314/diablo) · [기존 팀 README](https://github.com/unknownamed/diablo/blob/d65deb2e950fbba53cb83ac479bcddc3763e12c5/README.md)
