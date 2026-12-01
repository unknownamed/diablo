# Diablo · 창원을 배경으로 한 텍스트 RPG

창원 시청 로터리의 최윤덕 장군 동상과 누비자 자전거가 등장하는 C 콘솔 게임입니다. 고급자료구조 10팀이 지역 소재로 퀘스트를 만들고, 한 스테이지를 끝내면 다음 스테이지가 열리도록 구성했습니다.

## 게임에서 확인할 수 있는 것

| 장면 | 게임의 처리 |
| --- | --- |
| 퀘스트를 시작합니다. | 데이터 파일에서 이야기와 적을 읽고 전투를 진행합니다. |
| 보스를 쓰러뜨립니다. | 다음 퀘스트가 열리고, 완료한 보스전의 재도전을 제한합니다. |
| 캠프에서 포션을 삽니다. | 보유 한도를 넘어 골드만 소모하던 상황을 막습니다. |

황대겸은 팀 과제에서 퀘스트와 입력 처리 개선에 참여했습니다. [작성자별 커밋 기록](https://github.com/Gongdang0314/diablo/commits/main/?author=unknownamed) · [게임 코드](project02-diablo/Diablo-m-test.c) · [첫 퀘스트 데이터](project02-diablo/QUEST1_1.DAT)

## 실행

Linux와 macOS에서는 저장소 루트에서 아래 명령을 사용합니다. 게임 데이터를 찾을 수 있도록 소스와 데이터가 함께 있는 폴더에서 실행합니다.

```sh
cd project02-diablo
make
make run
```

[팀 원본 저장소](https://github.com/Gongdang0314/diablo) · [기존 팀 README](https://github.com/unknownamed/diablo/blob/d65deb2e950fbba53cb83ac479bcddc3763e12c5/README.md)
