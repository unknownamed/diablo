# diablo
2025년 2학기 고급자료구조 10팀 과제/텍스트 디아블로 게임

1. 문제 해결 과정 명시

- 원래 코드의 사용하지 않는 변수 주석처리, 불필요하게 중복되는 getch() 주석처리

- play1의 무한 재귀문을 tail recusion형식으로 고쳐서 컴파일러가 직접적으로 고쳐도 좋지만 명시적으로 직접 무한 loop형태로 변환하여 스택 오버 플로우를 방지함

- scanf뒤의 버퍼에 개행문자가 남는 문제가 있어서 이후 플레이어가 printf문 뒤의 getch로 대기가 되고 그다음 유저가 다읽고 유저의 입력을 받아서 넘어가는데 원래 기대 행동인데 입력버퍼에 남은 개행문자를 읽어서 이 동작이 제대로 수행되지않아 for (int c = 0; (c = getchar()) != '\n' && c != EOF;); 를 사용해 입력버퍼의 한 문자씩 계속 읽어와서 개행문자를 비운다면 종료시킴 eof검사를 하는 이유는 사용자가 키보드 ctrl z이나 ctrl d로 eof문자를 직접 삽입할수도있기 때문임

- monster.mp = monster.mp를 자신에게 자신을 또 할당하는 경우가있었는데 이경우 뭐시기 warning(main코드 컴파일해서 warning찾아야할듯)이 일어나 향후 문제가 될수있기 때문에 방지를 위해 monster.mp= random() + 형식으로 변경함

- openning스토리에서 기존엔 스토리 중간에 사용자가 입력을 하면 입력문자가 입력 버퍼에 남아 이후 다읽은 후 사용자가 키보드를 입력해야 넘어가도록 하는 getch가 제역할을 못하였지만 이를 해결하기 위해 kbhit으로 입력이있다면 버퍼를 비울수있도록 세 os에서 동일하게 동작하도록 표준함수인 getchar를 호출해 버퍼를 비우도록 하여 getch가 역할 할수있도록함

- window, linux, mac에서 코드 수정 없이 돌아가기 위해 전처리문인 #ifdef else #endif를 사용해서 만약 _WIN32라는 상수가 선언되어있으면 window에서 동작하는 코드를 포함하여 else문은 포함하지않고 컴파일하고 아니라면 linux와 mac에서 동작하는 else문을 포함하고 ifdef문의 포함하지않고 컴파일 하여 해결함

- window는 <conio.h>의 _kbhit()함수와 <windows.h>의 _getch와 sleep함수로 기존 linux와 mac의 <termios.h>와 <fctnl.h>의 tcattrbute와 ftcnl(nonblocking)을 사용해 만든 기존 kbhit의 wrapper함수를 대체하였음, <termios.h>의 tcattribute로 만든 기존 getch의 wrapper함수를 대체함 기존 delay의 내부로직 <unistd.h>의 usleep을 대체함

- window에서는 linux, mac의 터미널의 기본값이 utf-8의 encoding 방식이 아닌 터미널의 기본값이 지역별 Code Page라는 encoding방식을 사용하여 utf-8과 동일하지않기 때문에 프로그램 c소스파일은 utf-8로 encoding 되는데 반하여 윈도우에서 다른 encoding 방식을 쓰기 때문에 문자를 출력할때 출력이 제대로 되지않는 문제가 발생하여 이를 해결하기위해 window의 터미널의 encoding방식을 맞춰주기 위해 window일 경우 main함수에 #ifdef를 #endif사용하여 <windows.h>의 SetConsoleOutputCP(CP_UTF8);를 호출해 CP_UTF8라는 codepage로(encoding 방식) 설정하는 uint값을 받아서 