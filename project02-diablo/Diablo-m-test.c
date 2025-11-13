#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
// windows와 linux의 크로스 플랫폼을 위한 헤더파일 (linux에서는 실행해보지 못함 테스트 필요)
#ifdef _WIN32
#include <conio.h>
#include <windows.h>
#else
#include <termios.h>
#include <unistd.h>
#endif
#include <fcntl.h>

void Q1_1();
void Q1_2();
void Q1_3();
void Q1_4();
void Q1_5();
void Q1_6();
void Q2_1();
void Q2_2();
void Q2_3();
void Q2_4();
void Q2_5();
void Q2_6();
void Q3_1();
void Q3_2();
void Q3_3();
void Q3_4();
void Q3_5();
void Q3_6();
void Q4_1();
void Q4_2();
void Q4_3();           // 게임 스토리 퀘스트들 + 몬스터 세팅 + 유저의 퀘스트 클리어시 도전범위 확대
void h_m();            // 몬스터에게 입은 데미지
void set();            // 싸움 선택지 + levelup + 게임오버 조건 userhp == 0
void Opening();        // 오프닝스토리
void Load();           // 세이브파일에 저장된 캐릭터 정보 넣어서 불러오기
void Insert_magic();   // 마법종류정보 들고오기
void Insert_weapon();  // 무기종류정보 들고오기
void Insert_defence(); // 방어구종류정보 들고오기
void Play_1();         // 캠프 + 유저 스탯 회복 + 저장 etc 메뉴 역할
void Item_store();     // 포션 상점
void Defence_Store();  // 방어구 상점
void Save_option();    // 현재 캐릭터 상태를 세이브 파일에 저장
void Condition();      // 캐릭터 상태창
void Weapon_Store();   // 무기 상점
void Battle();         // 퀘스트 도전하기
void cheatcenter();    // 치트키 1008로 캠프에서 어떤 치트를 쓸껀지 선택가능
void M_A();            // 평타로 몬스터에게 넣은데미지
void Mg();             // 마법스킬으로 몬스터에게 넣은데미지
int my_random(int n);  // 0 - (n-1) 범위 랜덤함수, 캐릭터 스탯, 몬스터 스탯에 영향
char cancel = 0;       // 마법 취소시 알려주는 변수 메모리 최소화를 위해 char로 선언
char run = 0;          // 도망갔나 안갔나 알려주는 변수

// Windows 전용 함수 대체
void clrscr()
{
  printf("\033[2J\033[1;1H"); // 터미널 깨끗하게 + 커서 1,1
}

void textcolor(int color)
{ // 색깔넣기 + 그림판 꺼 재활용
  switch (color)
  {

  case 9:
  {
    int RED = 1;              ////main에 9 제일 작은 숫자 이걸 시작점(ANSI 코드 순서대로) 15(30검정은 배경색이랑 같아서 안보여서 빼고 빨강부터)
    printf("\033[3%dm", RED); // 빨간색 적용
    fflush(stdout);           // 바로 터미널에 적용(출력시키기)
    break;
  }

  case 10:
  {
    int GREEN = 2;              // 초록
    printf("\033[3%dm", GREEN); // 색 적용
    fflush(stdout);             // 바로 터미널에 적용(출력시키기)
    break;
  }

  case 11:
  {
    int YELLOW = 3;              // 노랑
    printf("\033[3%dm", YELLOW); // 색 적용
    fflush(stdout);              // 바로 터미널에 적용(출력시키기)
    break;
  }

  case 12:
  {
    int BLUE = 4;              // 파랑
    printf("\033[3%dm", BLUE); // 색 적용
    fflush(stdout);            // 바로 터미널에 적용(출력시키기)
    break;
  }

  case 13:
  {
    int MAGENTA = 5;              // 마젠타
    printf("\033[3%dm", MAGENTA); // 색 적용
    fflush(stdout);               // 바로 터미널에 적용(출력시키기)
    break;
  }

  case 14:
  {
    int CYAN = 6;              // 시안
    printf("\033[3%dm", CYAN); // 색 적용
    fflush(stdout);            // 바로 터미널에 적용(출력시키기)
    break;
  }

  case 15:
  {
    int WHITE = 7;              // 하얀색
    printf("\033[3%dm", WHITE); // 색 적용
    fflush(stdout);             // 바로 터미널에 적용(출력시키기)
    break;
  }

  case 16:
  {
    int ORIGIN = 9;              // 터미널 기본색 설정값
    printf("\033[3%dm", ORIGIN); // 색 적용
    fflush(stdout);              // 바로 터미널에 적용(출력시키기)
    break;
  }
  }
}

void gotoxy(int x, int y)
{
  printf("\033[%d;%dH", y, x); // printf로 터미널에 입력하기, CSI (Control Sequence Introducer)라는 규칙, 이스케이프 문자를 앞에 넣고 [ 뒤에는 일반문자로 취급하지않고 명령어로 취급함 y,x로 위치이동
}

void delay(int ms)
{
#ifdef _WIN32
  Sleep(ms);
#else
  usleep(ms * 1000); // 기존 <unistd.h>에 선언된 usleep의 인자 단위는 (1,000,000분의 1초)마이크로초 이것에 1000을 곱해주니 입력한것이 1이면 0.001초를 delay를 호출한 함수를 멈추게해줌
#endif
}

// kbhit 대체 (non-blocking 키 입력 확인)
int kbhit(void)
{ //<conio.h>에만 kbhit 존재 리눅스 유닉스는 지원x, 터미널 설정을 바꿔서 getchar는 사용자의 입력을 기다리지만 kbhit으로 사용자의 입력이없다면 프로그램의 실행을 막지않고 넘어갈수있음
#ifdef _WIN32
  return _kbhit();
#else
  struct termios oldt, newt; //<termios.h>내부에 구조체 선언되어있음
  int ch;
  int oldf;
  int hit = 0;
  // tcgetattr = terminal control get attribute 준말
  tcgetattr(STDIN_FILENO, &oldt); // 터미널의 현재 (STDIN_FILENO)표준입력(대부분의 경우, 키보드의 모든 설정) 읽고 저장하기, 모든것은 파일이다라는 유닉스/리눅스 원칙상 표준입력도 하나의 파일로 관리됨, 이것을 나중에 키보드가 사용자 입력받을때 프로그램 안멈출려고 잠깐 바꿨다가, 다시 키보드 입력상태 원복시키야해서 저장해놓음
  newt = oldt;
  newt.c_lflag &= ~(ICANON | ECHO);                // 현재 키보드 설정을 변경시킴, termios구조체 내부 변수중 1개인 c_lflg(사용자 상호작용 관련 설정(버퍼링/비버퍼링, 에코 여부,etc) 담당하는 termios구조체 내부변수)에 접근하여 설정 변경, ICANON(enter쳐야 입력), ECHO(사용자 입력문자 터미널에도 보여주기)를 ~(not)을 하고 &비트연산해서 꺼버림(문자 바로입력enter안쳐도, 사용자 입력문자 터미널에는 안보여줌)
  tcsetattr(STDIN_FILENO, TCSANOW, &newt);         // TCSANOW = terminal control set attribute now의 준말 지금 적용, newt에 저장된 변경된 키보드 설정으로 지금당장 적용
  oldf = fcntl(STDIN_FILENO, F_GETFL, 0);          // 현재 키보드의 설정 가져오기, STDIN_FILENO(키보드)의 F_GETFL(get file status flags 현재 설정)을 가져와라 새로 설정하는것도 아니고 정보만 가져오는거라서 0(자리만 채우기용도, F_GETFL에서는 세번째 parameter무시)를 넣어놓음
  fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK); // F_SETFL(set file status flag)로 뒤의 세번째 parameter값으로 설정해라. or연산으로 현재키보드 설정을 nonblocking(0 false)(비트 자리)이 기본설정이라서 or연산으로 nonblicking(1 true)(비트 자리) 설정 넣음(하나라도 1이면 1), 이제 입력기다린다고 프로그램 안멈춤

  ch = getchar(); // 설정 바꿨으니 바로 입력 받기, 입력문자도 터미널에는 안보이고, 프로그램도 사용자 입력기다린다고 안멈춤, 사용자 입력한다고 엔터도 추가로 안쳐도됨

  if (ch != EOF)
  {                    // getchar는 성공시 문자의 아스키 숫자를 반환하지만 문자값 받아오는거 실패시 -1(<stdio>에서 전처리 define상수로 EOF로 선언)을 반환하는데 EOF이면 입력이 없으니 다시 설정 원복시키고 아니면, 입력
    ungetc(ch, stdin); // 키보드 입력 버퍼에 다시 넣음, 사용자에게 입력받은 문자를,그래야 읽을수있음
    hit = 1;           // 입력 있었음 확인 return 값 1 true
  }

  tcsetattr(STDIN_FILENO, TCSANOW, &oldt); // 터미널의 키보드 설정 원상복구
  fcntl(STDIN_FILENO, F_SETFL, oldf);      // 키보드 설정 원상복구, fcntl = File Control(<fcntl.h>에 선언됨), 키보드의 차단,비차단 설정을 여기서 할수있음

  return hit; // 입력 없었음 확인 return 값 0 false
#endif
}

int getch(void)
{ // 사용자가 입력하면 엔터안쳐도 입력되고 터미널에도 사용자 입력이 출력안되게함
#ifdef _WIN32
  return _getch();
#else
  struct termios oldattr, newattr;
  int ch;
  tcgetattr(STDIN_FILENO, &oldattr);
  newattr = oldattr;
  newattr.c_lflag &= ~(ICANON | ECHO);
  tcsetattr(STDIN_FILENO, TCSANOW, &newattr);
  ch = getchar();
  tcsetattr(STDIN_FILENO, TCSANOW, &oldattr);
  return ch;
#endif
}

int my_random(int n)
{ // 숫자범위를 입력하면 그 범위 내에서 랜덤한 숫자를 반환 7이면, 0부터 6까지의 숫자 반환
  if (n <= 0)
    return 0;
  return rand() % n;
}

void randomize()
{ // rand함수의 seed값으로 초기시간부터 흐른 초의 값으로 설정
  srand(time(NULL));
}

struct monster_struct
{ // 몬스터의 상태창
  char name[100];
  int lv;
  int hp;
  int mp;
  int attack;
  int exp;
  int gold;
  int defence;
  int nhp; // 아이템 착용시 체력
  int nmp; // 아이템 착용시 마나
} monster;
struct magic_sturct
{ // 스킬의 상태창
  char name[100];
  int power;
  int ump; // 소비마나
  int lv;
} magic[8]; // 마법종류 8개가 전부라서 8개만 선언
struct defence_struct
{ // 방어구 상태창?
  char name[100];
  int defence;
  int hp; // 아이템 추가체력
  int mp; // 아이템 추가마나
  int cost;
} defence[100]; // 왜 방어구가 12종류 밖에없는데 100개인지는 모르겠으나 확장성인듯
struct weapon_struct
{ // 무기 상태창
  char name[100];
  int power;
  int hp_bonus; // 아이템 추가체력
  int mp_bonus; // 아이템 추가마나
  int cost;
} weapon[100]; // 왜 무기가 12종류 밖에없는데 100개인지는 모르겠으나 확장성인듯
struct my_sturct
{ // 사용자 캐릭터 상태창
  char name[100];
  int item[8];
  int cs; // character selected? 선택된 캐릭터 종류?
  int lv;
  int hp;  // 최대 체력
  int nhp; // 현재 체력
  int mp;  // 최대 마나
  int nmp; // 현재 마나
  int attack;
  int exp; // 다음 레벨업에 필요한 경험치량을 나타냄, 점차 감소되다가 0이되면 레벨업
  int gold;
  int defence; // 방어구 상태
  int wh;      // where? 유저가 퀘스트 어디까지 도전할수있는지
  int code;
} user;

// int cheat = 0;//안쓰는 변수
int l_m, count1, count2; // count1은 무기 종류 개수, count2는 방어구 종류 개수, leave moster? 살아남은 남은? 몬스터수?
int main()
{
#ifdef _WIN32
  SetConsoleOutputCP(CP_UTF8); // 콘솔 출력 인코딩을 UTF-8로 설정
#endif
  int a;       // 메뉴 번호 1, 2, 3
  randomize(); // 랜덤함수의 시드값설정
  // cheat = 0;//왜필요하지? cheat는 나중에 게임당 cheat사용횟수 제한하려고하는건가 현재는 안씀
  while (1)
  {
    clrscr();      // 화면 지우고 깨끗한 화면에서 시작
    textcolor(15); // 색넣기 - 하얀색
    // clrscr();//이미 깨끗이 다 지워서 있으나 없으나 동작이 똑같음
    printf("\n\n\n\n\n\n");
    printf("\n            ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓");
    printf("\n            ┃                                            ┃");
    printf("\n            ┃              Text Diablo III               ┃");
    printf("\n            ┃            Title: 하수구의 군주            ┃");
    printf("\n            ┃                             Demo V0.99     ┃");
    printf("\n            ┃               1. New Game                  ┃");
    printf("\n            ┃               2. Load Game                 ┃");
    printf("\n            ┃               3. End                       ┃");
    printf("\n            ┃ Press Input number:                        ┃");
    printf("\n            ┃                          Copy Left 2025    ┃");
    printf("\n            ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛"); // 메뉴 화면
    gotoxy(35, 16);
    if (scanf("%d", &a) != 1)
    {
      int c;
      while ((c = getchar()) != '\n' && c != EOF)
        ;
      printf("\n\n\n숫자만 입력하세요. \n<Enter>");
      getch();
      continue;
    }

    for (int c = 0; (c = getchar()) != '\n' && c != EOF;)
      ; // 입력버퍼 비우기
    if (a > 0 && a <= 3)
    {
      break; // 메뉴번호 1,2,3이면 실행, 반복문을 빠져나가 사용자의 입력을 그만 받고 실행
    }
    else
    {
      printf("\n\n\n1~3 숫자만 입력하세요. \n<Enter>");
      getch();
      continue;
    }
  }
  if (a == 1)
    Opening(); // 오프닝 스토리로 넘어감
  if (a == 2)
    Load(); // 이전 게임 파일에서 기록 받아옴
  if (a == 3)
    exit(0);        // 종료 함수 <stdio.h>, 정상종료시 인자 0
  Insert_magic();   // 파일 내 캐릭터 마법스킬 불러오기
  Insert_weapon();  // 파일 내 무기 정보 들고오기
  Insert_defence(); // 파일 내 방어구 정보 들고오기
  Play_1();
  return 0;
}
void Insert_weapon() // 파일에있는 무기 정보 들고오기
{
  int i;
  FILE *fp13 = fopen("WEAPON.QWE", "r"); // 읽기모드(기본은 텍스트읽기모드)로 파일 열기
  if (fp13 == NULL)
  {
    printf("\nFile open error");
    exit(1);
  }
  fscanf(fp13, "%d", &count1); // 무기 개수를 읽어와서 저장
  for (i = 0; i < count1; i++) // 이름은 배열이니 &안써도됨
    fscanf(fp13, "%s %d %d %d %d", weapon[i].name, &weapon[i].power, &weapon[i].hp_bonus, &weapon[i].mp_bonus, &weapon[i].cost);
  fclose(fp13);
  return;
}
void Insert_defence() // 파일에있는 방어구 정보 들고오기
{
  int i;
  FILE *fp56 = fopen("DEFENCE.QWE", "rt");
  if (fp56 == NULL)
  {
    printf("\nFile open error");
    exit(1);
  }
  fscanf(fp56, "%d", &count2);
  for (i = 0; i < count2; i++)
    fscanf(fp56, "%s %d %d %d %d", defence[i].name, &defence[i].defence, &defence[i].hp, &defence[i].mp, &defence[i].cost);
  fclose(fp56);
  return;
}
void Play_1() // 게임의 광장느낌 집? 캠프, 여기서 플레이어는 스탯 아이템사고 저장하고 메인 메뉴같은느낌
{
  int i, q; // 사용자 입력 받는 변수

  while (1) // 리커젼 무한 재귀 -> 무한 반복문 -> 메모리 과사용 줄이기, 스택오버플로우 예방
  {
    clrscr();
    user.nhp = user.hp; // 현재 피 hp만땅채우기, 퀘스트 깨면서 깍인 hp
    user.nmp = user.mp;
    for (i = 0; i < 8; i++)  // 각 아이템 + 방어력을
      if (user.item[i] > 20) // 포션 종류 싹돌면서 최대수량 20개로 맞춰버림, 그래도 무한반복문 아니니 더 살수있는거 아니냐 할수도있지만, 매입력후에 다시 자기자신을 부름 종료조건은 exit를 부를때밖에없음
      {
        user.item[i] = 20;
        printf("%d번 포션의 수량이 20개 이상이 되어서 자동으로 소모됩니다", i + 1);
        getch(); // 문구 읽을때까지 시간줌 사용자가 입력해야 넘어감
        clrscr();
      } // 포션은 20개를 넘을수 없음
    if (user.defence > 20) // 방어력최대를 20으로 맞춰버림
    {
      user.defence = 20;
      printf("디펜스가 20이상이 되면 자동으로 디펜스가 하락됩니다.");
      getch();
      clrscr();
    } // 방어력은 20을 넘을수없음
    printf("     ━━━━━━━━━ Camp ━━━━━━━━\n\n");
    printf("                    1. Condition                  \n");
    printf("                    2. Item Store                 \n");
    printf("                    3. Weapon Store               \n");
    printf("                    4. Armor Store                \n");
    printf("                    5. Battle Quest               \n");
    printf("                    6. Save                       \n");
    printf("                    7. Exit                       \n");
    printf("   Please Insert Number:                          \n");
    gotoxy(26, 10); // 개행문자까지 세면 10번째 줄에 출력하는게 맞음
    if (scanf("%d", &q) != 1)
    {
      int c;
      while ((c = getchar()) != '\n' && c != EOF)
        ;
      printf("\n\n\n숫자만 입력하세요. \n<Enter>");
      getch();
      continue;
    }
    for (int c = 0; (c = getchar()) != '\n' && c != EOF;)
      ; // 입력버퍼 비우기
    if (q == 2)
      Item_store(); // 포션 구매
    if (q == 4)
      Defence_Store(); // 방어구 구매
    if (q == 6)
      Save_option(); // 저장하기
    if (q == 7)
      exit(0); // 프로그램 종료
    if (q == 1)
      Condition(); // 캐릭터 상태창
    if (q == 3)
      Weapon_Store(); // 무기 구매
    if (q == 5)
      Battle(); // 퀘스트 깨러가기
    if (q == 1008)
      cheatcenter(); // 숨겨진 치트코드 1008입력시 무지막지한 치트사용이 가능함
  }
  return;
}

void cheatcenter() //?? 합법치트?
{
  int ca; // 사용자 입력
  while (1)
  {
    clrscr(); // 치트 선택지 나오기전에 깨끗이
    printf("\n1.Money + 10000");
    printf("\n2.Att + 1");
    printf("\n3.Hp + 10");
    printf("\n4.Mp + 10");
    printf("\n5.Waypoint +1");
    printf("\nInput Number:");
    gotoxy(14, 7);
    if (scanf("%d", &ca) != 1)
    {
      int c;
      while ((c = getchar()) != '\n' && c != EOF)
        ;
      printf("\n\n\n숫자만 입력하세요. \n<Enter>");
      getch();
      continue;
    }
    for (int c = 0; (c = getchar()) != '\n' && c != EOF;)
      ; // 입력버퍼 비우기
    if (ca < 1 || ca > 5)
    {
      printf("\n\n\n1~5 숫자만 입력하세요. \n<Enter>");
      getch();
      continue;
    }
    switch (ca)
    {
    case 1:
      user.gold += 10000;
      break;
    case 2:
      user.attack += 1;
      break;
    case 3:
      user.hp += 10;
      break;
    case 4:
      user.mp += 10;
      break;
    case 5:
      user.wh += 1;
      break;
    }
    printf("\nComplete!"); // 치트 적용 완료 문구
    getch();
    break;
  }
  return;
}
void Battle() // 퀘스트 진행 선택하는 함수
{
  // int i, j, k;//안쓰는 변수
  int l, time; // l은 퀘스트 선택
  FILE *fp24;
  while (1)
  {
    // int i;//안쓰는 변수
    char data;
    textcolor(15);
    clrscr();
    printf("  ┏━━━━━━━━━━┳━━━━━━━━━━┳━━━━━━━━━━┳━━━━━━━━━━┓\n");
    printf("  ┃  A C T 1 ┃  A C T 2 ┃  A C T 3 ┃  A C T 4 ┃\n");
    printf("  ┣━━━━━━━━━━╋━━━━━━━━━━╋━━━━━━━━━━╋━━━━━━━━━━┫\n");
    printf("  ┃1. Quest 1┃7. Quest 1┃13.Quest 1┃19.Quest 1┃\n");
    printf("  ┃2. Quest 2┃8. Quest 2┃14.Quest 2┃20.Quest 2┃\n");
    printf("  ┃3. Quest 3┃9. Quest 3┃15.Quest 3┃21.Quest 3┃\n");
    printf("  ┃4. Quest 4┃10 Quest 4┃16.Quest 4┃0. Exit   ┃\n");
    printf("  ┃5. Quest 5┃11 Quest 5┃17.Quest 5┃          ┃\n");
    printf("  ┃6. Quest 6┃12 Quest 6┃18.Quest 6┃          ┃\n");
    printf("  ┗━━━━━━━━━━┻━━━━━━━━━━┻━━━━━━━━━━┻━━━━━━━━━━┛\n");
    printf("Select Quest Number(1~%2d):", user.wh); // 유저가 클리어한 곳까지만 갈수있음
    gotoxy(28, 11);                                 //: 위치가 27이라서 입력이랑 겹쳐서 : 사라짐
    if (scanf("%d", &l) != 1)
    {
      int c;
      while ((c = getchar()) != '\n' && c != EOF)
        ;
      printf("\n\n\n숫자만 입력하세요. \n<Enter>");
      getch();
      continue;
    }
    for (int c = 0; (c = getchar()) != '\n' && c != EOF;)
      ;                       // 입력버퍼 비우기
    if (l < 0 || l > user.wh) // 사용자가 클리한한거 고려해서 갈수있는데가 제한됨
    {
      printf("\n You can't go there....");
      getch();
      continue; // 다시 입력 받기
    }
    if (l == 1)
      fp24 = fopen("QUEST1_1.DAT", "rt");
    if (l == 2)
      fp24 = fopen("QUEST1_2.DAT", "rt");
    if (l == 3)
      fp24 = fopen("QUEST1_3.DAT", "rt");
    if (l == 4)
      fp24 = fopen("QUEST1_4.DAT", "rt");
    if (l == 5)
      fp24 = fopen("QUEST1_5.DAT", "rt");
    if (l == 6)
      fp24 = fopen("QUEST1_6.DAT", "rt");
    if (l == 7)
      fp24 = fopen("QUEST2_1.DAT", "rt");
    if (l == 8)
      fp24 = fopen("QUEST2_2.DAT", "rt");
    if (l == 9)
      fp24 = fopen("QUEST2_3.DAT", "rt");
    if (l == 10)
      fp24 = fopen("QUEST2_4.DAT", "rt");
    if (l == 11)
      fp24 = fopen("QUEST2_5.DAT", "rt");
    if (l == 12)
      fp24 = fopen("QUEST2_6.DAT", "rt");
    if (l == 13)
      fp24 = fopen("QUEST3_1.DAT", "rt");
    if (l == 14)
      fp24 = fopen("QUEST3_2.DAT", "rt");
    if (l == 15)
      fp24 = fopen("QUEST3_3.DAT", "rt");
    if (l == 16)
      fp24 = fopen("QUEST3_4.DAT", "rt");
    if (l == 17)
      fp24 = fopen("QUEST3_5.DAT", "rt");
    if (l == 18)
      fp24 = fopen("QUEST3_6.DAT", "rt");
    if (l == 19)
      fp24 = fopen("QUEST4_1.DAT", "rt");
    if (l == 20)
      fp24 = fopen("QUEST4_2.DAT", "rt");
    if (l == 21)
      fp24 = fopen("QUEST4_3.DAT", "rt");
    if (l == 0)
      break; // battle함수 종료후 play_1으로 돌아가기
    if (fp24 == NULL)
    {
      printf("\nFile open error");
      exit(1);
    }
    if (l > 0 && l <= user.wh) // 퀘스트 접근 가능하다면
    {
      clrscr();
      printf("\n "); // 개행하고
      time = 30;
      while (fscanf(fp24, "%c", &data) != EOF)
      {
        if (kbhit())
          time = 0;
        printf("%c", data);
        fflush(stdout); // 한글자씩 보이는 효과 보여줄려고, wsl(완전한 리눅스환경은 아니라 동작 차이나는것같은데)에서 이거는 없어도 되긴했지만 일단 있는게 좋을것같긴한데 수정하지말라니깐...어카지
        delay(time);    // 0.001*30 0.03초 멈췄다가
      }
      if (time == 0) // 만약 중간에 입력해서 스토리 뛰어 넘기기 했다면 kbhit에 키가 남아서 그 키넘기고 마지막 getch로 스토리 읽을시간줌
        getch();
      getch(); // 그냥 딜레이 있는채로 읽었다면 마지막 getch만 해서 퀘스트 시작전에 읽을 시간줌
    }
    if (l == 1)
      Q1_1();
    if (l == 2)
      Q1_2();
    if (l == 3)
      Q1_3();
    if (l == 4)
      Q1_4();
    if (l == 5)
      Q1_5();
    if (l == 6)
      Q1_6();
    if (l == 7)
      Q2_1();
    if (l == 8)
      Q2_2();
    if (l == 9)
      Q2_3();
    if (l == 10)
      Q2_4();
    if (l == 11)
      Q2_5();
    if (l == 12)
      Q2_6();
    if (l == 13)
      Q3_1();
    if (l == 14)
      Q3_2();
    if (l == 15)
      Q3_3();
    if (l == 16)
      Q3_4();
    if (l == 17)
      Q3_5();
    if (l == 18)
      Q3_6();
    if (l == 19)
      Q4_1();
    if (l == 20)
      Q4_2();
    if (l == 21)
      Q4_3();
  }
  return;
}
void Potion() // 포션 먹기
{
  int l;
  printf("\n    M    E    N    U          YOURS ");
  printf("\n━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━");
  printf("\n  1.Light Healing Potion     [ %3d ]", user.item[0]);
  printf("\n  2.Light Mana Potion        [ %3d ]", user.item[1]);
  printf("\n  3.Super Healing Potion     [ %3d ]", user.item[2]);
  printf("\n  4.Super Mana Potion        [ %3d ]", user.item[3]);
  printf("\n  5.Great Healing Potion     [ %3d ]", user.item[4]);
  printf("\n  6.Great Mana Potion        [ %3d ]", user.item[5]);
  printf("\n  7.Full Helating Potion     [ %3d ]", user.item[6]);
  printf("\n  8.Full Mana Potion         [ %3d ]", user.item[7]);
  printf("\n  9.OUT  		         ");
  printf("\n━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━");
  while (1)
  {
    printf("\nWhat you eat? :  ");
    if (scanf("%d", &l) != 1)
    {
      int c;
      while ((c = getchar()) != '\n' && c != EOF)
        ;
      printf("\n\n\n숫자만 입력하세요. \n<Enter>");
      getch();
      continue;
    }
    for (int c = 0; (c = getchar()) != '\n' && c != EOF;)
      ; // 입력버퍼 비우기
    if (l < 1 || l > 9)
    {
      printf("\n\n\n1~9 숫자만 입력하세요. \n<Enter>");
      getch();
      continue;
    }

    if (l == 9)
      return; // 포션먹는함수를 종료시켜서 다시 set으로 돌아감

    // if (l == 9)
    // set();                   // 다시 배틀로 돌아가기 set,퀘스트 현장으로 돌아가기, 스택오버플로우 위험
    if (user.item[l - 1] != 0) // 포션이 0개아니라면 포션먹기
    {
      switch (l)
      {
      case 1:
        user.nhp += 25;
        if (user.nhp > user.hp)
          user.nhp = user.hp;
        user.item[0]--;
        break;
      case 2:
        user.nmp += 25;
        if (user.nmp > user.mp)
          user.nmp = user.mp;
        user.item[1]--;
        break;
      case 3:
        user.nhp += 50;
        if (user.nhp > user.hp)
          user.nhp = user.hp;
        user.item[2]--;
        break;
      case 4:
        user.nmp += 50;
        if (user.nmp > user.mp)
          user.nmp = user.mp;
        user.item[3]--;
        break;
      case 5:
        user.nhp += 100;
        if (user.nhp > user.hp)
          user.nhp = user.hp;
        user.item[4]--;
        break;
      case 6:
        user.nmp += 100;
        if (user.nmp > user.mp)
          user.nmp = user.mp;
        user.item[5]--;
        break;
      case 7:
        user.nhp = user.hp; // 풀피만들기
        user.item[6]--;
        break;
      case 8:
        user.nmp = user.mp; // 풀마나만들기
        user.item[7]--;
        break;
      }
      h_m(); // 몬스터턴, 유저가 포션먹어서 한턴씀, 몬스터에게 공격은 안했으니 몬스터 살아있고 몬스터는 무조건 공격함
    }
    else // 선택 포션의 유저가 가진 포션이 없음
    {
      printf("You don't have that potion!!!");
      getch();
      gotoxy(1, 25);//입력문구쪽으로 커서를 이동시키고 깨끗하게 지워주기
      printf("                                                                          \n");
      printf("                                                                          ");//문구들 지워주기
      gotoxy(1, 24);//입력문구가 다시 처음처럼 표시될수있게 문구 옮겨주기
      continue; // 다시 입력 받기 다른 포션으로
      // set();//스택오버플로우가능성
    }
    break;
  }
  return;
}

void Weapon_Store() // 무기 상점 함수
{
  // int j, k;//안쓰는 변수
  int i, l;
  while (1)
  {
    clrscr(); // 메뉴출력전에 화면 깨끗이
    printf("             M    E    N    U     POWER  BONUS-HP  BONUS-MP   G O L D\n");
    printf("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n");
    for (i = 0; i < count1; i++) // 무기 종류 개수 만큼만 무기 찍기
      printf("%d.%30s     [%4d]  [%4d]  [%4d]   [%4d]\n", i + 1, weapon[i].name, weapon[i].power, weapon[i].hp_bonus, weapon[i].mp_bonus, weapon[i].cost);
    printf("%d.Out\n", count1 + 1); // 무기찍고 나가는 버튼찍기
    printf("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━");
    printf("\nWhat do you Need? :    GOLD: %5d", user.gold);
    gotoxy(20, 5 + count1);
    if (scanf("%d", &l) != 1)
    {
      int c;
      while ((c = getchar()) != '\n' && c != EOF)
        ;
      printf("\n\n\n숫자만 입력하세요. \n<Enter>");
      getch();
      continue;
    } //+5인이유 print menu 1줄, 작대기 1줄, 나가기버튼 1줄, 작대기 1줄, 이제 입력받아야하는 곳 1줄
    for (int c = 0; (c = getchar()) != '\n' && c != EOF;)
      ; // 입력버퍼 비우기
    if (l < 1 || l > count1 + 1)
      continue; // 선택지 아니면 다시 입력 받기
    if (l == count1 + 1)
      break; // 나가기면 무한 반복문 나가기하고 종료
    if (weapon[l - 1].cost > user.gold && l > 0 && l < count1 + 1)
    {
      printf("\n Need More Money");
      getch();
      continue;
    } // 유저가 살수없을때, l-1은 무기번호때문에 +1해줬음 앞에서
    else // 유저가 살수있을때
    {
      user.gold -= weapon[l - 1].cost;   // 돈썼음
      user.hp += weapon[l - 1].hp_bonus; // 무기 보너스 스탯
      user.mp += weapon[l - 1].mp_bonus;
      user.attack += weapon[l - 1].power;
      clrscr();                                                                                                // 메뉴 지우기
      printf("\nH    P: %3d + %3d -> %3d", user.hp - weapon[l - 1].hp_bonus, weapon[l - 1].hp_bonus, user.hp); // 증가치 보여줌
      printf("\nM    P: %3d + %3d -> %3d", user.mp - weapon[l - 1].mp_bonus, weapon[l - 1].mp_bonus, user.mp);
      printf("\nATTACK: %3d + %3d -> %3d", user.attack - weapon[l - 1].power, weapon[l - 1].power, user.attack);
      getch(); // 사용자 입력대기하며 다음화면 넘어가기 기다림
    }
  }
  return;
}
void Defence_Store() // 방어구 상점
{
  // int j, k;//안쓰는 변수
  int i, l;
  while (1)
  {
    clrscr();
    printf("             M    E    N    U    DEFENCE BONUS-HP  BONUS-MP   G O L D\n");
    printf("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n");
    for (i = 0; i < count2; i++)
      printf("%d.%30s     [%4d]  [%4d]  [%4d]   [%4d]\n", i + 1, defence[i].name, defence[i].defence, defence[i].hp, defence[i].mp, defence[i].cost);
    printf("%d.Out\n", count2 + 1);
    printf("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━");
    printf("\n*디펜스는 20 까지로 제한됩니다.");
    printf("\nWhat do you Need? :    GOLD: %5d", user.gold);
    gotoxy(20, 6 + count2);
    if (scanf("%d", &l) != 1)
    {
      int c;
      while ((c = getchar()) != '\n' && c != EOF)
        ;
      printf("\n\n\n숫자만 입력하세요. \n<Enter>");
      getch();
      continue;
    }
    for (int c = 0; (c = getchar()) != '\n' && c != EOF;)
      ; // 입력버퍼 비우기
    if (l < 1 || l > count2 + 1)
      continue;
    if (l == count2 + 1)
      break;
    if (defence[l - 1].cost > user.gold && l > 0 && l < count2 + 1)
    {
      printf("\n Need More Money");
      getch();
      continue;
    }
    else
    {
      user.gold -= defence[l - 1].cost;
      user.hp += defence[l - 1].hp;
      user.mp += defence[l - 1].mp;
      user.defence += defence[l - 1].defence;
      clrscr();
      printf("\nH    P : %3d + %3d -> %3d", user.hp - defence[l - 1].hp, defence[l - 1].hp, user.hp);
      printf("\nM    P : %3d + %3d -> %3d", user.mp - defence[l - 1].mp, defence[l - 1].mp, user.mp);
      printf("\nDEFENCE: %3d + %3d -> %3d", user.defence - defence[l - 1].defence, defence[l - 1].defence, user.defence);
      getch();
    }
  }
  return;
}
void Item_store() // 포션 상점
{
  int cost[8] = {50, 50, 100, 100, 500, 500, 1000, 1000}; // 포션 값, 이거는 파일에서 들고오는게 아니라서 이렇게함
  // int i, j, k;//안쓰는 변수
  int l;
  while (1)
  {
    clrscr();
    printf("\n    M    E    N    U       GOLD      YOURS ");
    printf("\n━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━");
    printf("\n  1.Light Healing Potion   [ 50 ]    [ %3d ]", user.item[0]);
    printf("\n  2.Light Mana Potion      [ 50 ]    [ %3d ]", user.item[1]);
    printf("\n  3.Super Healing Potion   [ 100]    [ %3d ]", user.item[2]);
    printf("\n  4.Super Mana Potion      [ 100]    [ %3d ]", user.item[3]);
    printf("\n  5.Great Healing Potion   [ 500]    [ %3d ]", user.item[4]);
    printf("\n  6.Great Mana Potion      [ 500]    [ %3d ]", user.item[5]);
    printf("\n  7.Full Helating Potion   [1000]    [ %3d ]", user.item[6]);
    printf("\n  8.Full Mana Potion       [1000]    [ %3d ]", user.item[7]);
    printf("\n  9.OUT  		         ");
    printf("\n━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━");
    printf("\nWhat do you Need? :    GOLD: %5d", user.gold);
    gotoxy(20, 14);
    if (scanf("%d", &l) != 1)
    {
      int c;
      while ((c = getchar()) != '\n' && c != EOF)
        ;
      printf("\n\n\n숫자만 입력하세요. \n<Enter>");
      getch();
      continue;
    }
    for (int c = 0; (c = getchar()) != '\n' && c != EOF;)
      ; // 입력버퍼 비우기
    if (l <= 0 || l >= 10)
      continue;
    if (l == 9)
      break;
    if (cost[l - 1] > user.gold && l > 0 && l < 9)
    {
      clrscr();
      printf("\n Need More Money");
      getch();
      continue;
    }
    else if (user.item[l - 1] >= 20) // 20개 넘게는 사면안됨, 몬스터 보너스 포션이 삭제가 무조건되나? 버튼 개빨리누르면 안될지도모르니 일단 >= 이걸로
    {
      clrscr();
      printf("각 포션의 수량이 20개 이상부터는 더 이상 구매할 수 없습니다. <Enter>"); // 몬스터한테 보너스 받았을때 포션 그거 날리게하는거는 남겨두는게 좋은듯
      getch();                                                                        // 문구 읽을때까지 시간줌 사용자가 입력해야 넘어감
      continue;
    }
    else
    {
      user.gold -= cost[l - 1];
      user.item[l - 1]++;
    }
  }
  return;
}
void Save_option() // 현재 유저정보를 세이브파일에 넣는 함수
{

  FILE *fp3;
  clrscr();                                                                                         // 세이브 눌렀으니 한번지우고 세이브 완료 문구 보여주기위해
  user.code = (user.lv + user.cs + user.nhp + user.nmp + user.gold + user.exp) / user.lv + user.lv; //
  fp3 = fopen("SAVEDATA.SAV", "w+");
  if (fp3 == NULL)
  {
    printf("\nFile open error");
    exit(1);
  }
  fprintf(fp3, "%s", user.name);
  fprintf(fp3, "\n%d", user.lv);
  fprintf(fp3, "\n%d", user.cs);
  fprintf(fp3, "\n%d", user.hp);
  fprintf(fp3, "\n%d", user.nhp);
  fprintf(fp3, "\n%d", user.mp);
  fprintf(fp3, "\n%d", user.nmp);
  fprintf(fp3, "\n%d", user.exp);
  fprintf(fp3, "\n%d", user.attack);
  fprintf(fp3, "\n%d", user.gold);
  fprintf(fp3, "\n%d", user.defence);
  fprintf(fp3, "\n%d", user.wh);
  fprintf(fp3, "\n%d", user.code);
  fprintf(fp3, "\n%d", user.item[0]);
  fprintf(fp3, "\n%d", user.item[1]);
  fprintf(fp3, "\n%d", user.item[2]);
  fprintf(fp3, "\n%d", user.item[3]);
  fprintf(fp3, "\n%d", user.item[4]);
  fprintf(fp3, "\n%d", user.item[5]);
  fprintf(fp3, "\n%d", user.item[6]);
  fprintf(fp3, "\n%d", user.item[7]);
  fclose(fp3);
  printf("\n 세이브가 완료되었습니다<Enter>"); // 세이브 완료 문구
  getch();                                     // 그다음 사용자의 입력이 들어오기 전까지 기다림
  return;
}
void Condition() // 유저 상태창
{
  int i;
  clrscr();
  textcolor(15);
  printf("\n");
  printf("          N   a  m   e: %s\n", user.name);
  printf("          L e  v  e  l: %d\n", user.lv);
  printf("          H          P: %d/%d\n", user.nhp, user.hp);
  printf("          M          P: %d/%d\n", user.nmp, user.mp);
  printf("          Attack Point: %d ~ %d\n", user.attack - 2, user.attack + 2); //??왜 -2 +2 범위지?
  printf("          DefencePoint: %d\n", user.defence);
  printf("          Need     Exp: %d \n", user.exp);
  printf("          G   O  L   D: %d \n", user.gold);
  textcolor(15);
  printf("     Can Private Magic: \n ");
  printf("\n━━━━━━━━━━━━━━━━━━━━━━━━┳━━━━━━━━━━━━━━┳━━━━━━━━━━┳━━━━━━━━━━━━━");
  textcolor(15);
  for (i = 0; i < 8; i++)
  {
    if (magic[i].lv <= user.lv) // 유저 레벨에 따라 마법 스킬 쓸수있는 범위가 달라짐
    {
      printf("\n NAME: %16s ┃  Damage: %3d ┃ Mp: %4d ┃  Level: %3d", magic[i].name, magic[i].power, magic[i].ump, magic[i].lv);
    }
  }
  textcolor(15);
  printf("\n━━━━━━━━━━━━━━━━━━━━━━━━┻━━━━━━━━━━━━━━┻━━━━━━━━━━┻━━━━━━━━━━━━━");
  printf("\n\n\n  < E N T E R >");
  getch();
  return;
}
void Insert_magic() // openinig에서 캐릭터 1,2,3 이외 입력일 경우 fp2는 초기화 되지않아 쓰레기값이 주소로 인식되어 segement fault에러가 발생
{
  FILE *fp2 = NULL; // 파일을 가리키는 파일 포인터
  int i;
  if (user.cs == 1)
    fp2 = fopen("AMAMAGIC.DAT", "rt");
  if (user.cs == 2)
    fp2 = fopen("SOCMAGIC.DAT", "rt");
  if (user.cs == 3)
    fp2 = fopen("NECMAGIC.DAT", "rt");
  if (fp2 == NULL)
  {
    printf("\nFile open error");
    exit(1);
  }
  for (i = 0; i < 8; i++)                                                                    // magic[i].name은 배열이라서 &로 주소 안들고와도 차피 주소임
    fscanf(fp2, "%s %d %d %d", magic[i].name, &magic[i].power, &magic[i].ump, &magic[i].lv); // 마법(캐릭터 스킬) 정보 전부 들고옴
  fclose(fp2);                                                                               // 자원반환
  return;
}
void Load() // 세이브 파일에서 저장된 캐릭터 정보를 들고와서 현재 게임의 캐릭터에게 정보를 집어넣음
{
  // char d[100];//안쓰임
  char name[30];                                                      // 캐릭터 종류(이름)
  int code, lv, cs, nmp, defence, gold, mp, nhp, hp, exp, attack, wh; // 파일 조작 검사 + 캐릭터 스탯
  FILE *fp1;
  clrscr();                          // 혹시 파일 조작이있었을경우 경고문구를 잘보이게 하기 위해 깨끗이
  fp1 = fopen("SAVEDATA.SAV", "rt"); // 파일 읽기모드로 열기
  if (fp1 == NULL)
  {
    printf("\nFile open error");
    exit(1);
  }
  fscanf(fp1, "%s", name);
  fscanf(fp1, "%d", &lv);
  fscanf(fp1, "%d", &cs);
  fscanf(fp1, "%d", &hp);
  fscanf(fp1, "%d", &nhp);
  fscanf(fp1, "%d", &mp);
  fscanf(fp1, "%d", &nmp);
  fscanf(fp1, "%d", &exp);
  fscanf(fp1, "%d", &attack);
  fscanf(fp1, "%d", &gold);
  fscanf(fp1, "%d", &defence);
  fscanf(fp1, "%d", &wh);
  fscanf(fp1, "%d", &code);
  fscanf(fp1, "%d", &user.item[0]);
  fscanf(fp1, "%d", &user.item[1]);
  fscanf(fp1, "%d", &user.item[2]);
  fscanf(fp1, "%d", &user.item[3]);
  fscanf(fp1, "%d", &user.item[4]);
  fscanf(fp1, "%d", &user.item[5]);
  fscanf(fp1, "%d", &user.item[6]);
  fscanf(fp1, "%d", &user.item[7]);

  strcpy(user.name, name); // 파일에 있던 정보 현재 캐릭터에 넣기
  user.gold = gold;
  user.lv = lv;
  user.cs = cs;
  user.hp = hp;
  user.nhp = nhp;
  user.mp = mp;
  user.nmp = nmp;
  user.exp = exp;
  user.attack = attack;
  // user.gold=gold;//위에 이미 한번 넣음
  user.defence = defence;
  user.wh = wh;
  fclose(fp1);
  if (code != (user.lv + user.cs + user.nhp + user.nmp + user.gold + user.exp) / user.lv + user.lv)
  {                                                                  // 게임 파일이 저장될때 캐릭터 정보랑 바뀌었으면 숫자가 달라진걸 검사
    printf("이런 치사한넘 .. 이런 게임을 에디트 하려 하다니... !!"); // 파일 조작하지마라는 경고 문구
    getch();
    exit(0);
  }
  return;
}
void Opening() // 오프닝 스토리 + 유저 캐릭터 선택
{
  FILE *fp0 = fopen("OPENING.QWE", "rt"); // 오프닝 스토리파일 열기
  if (fp0 == NULL)
  {
    printf("\nFile open error");
    exit(1);
  }
  int ch, i;
  char data;
  randomize();                            // 랜덤 시드 재설정
  clrscr();                               // 화면 깨끗이 지우고 다음화면보여주기위한 준비
  while (fscanf(fp0, "%c", &data) != EOF) // 파일의 데이터 읽는 함수, EOF일때 return바로 data에 저장 X, 파일 끝까지(즉 모든 텍스트를 읽을때 동안 반복 한글자씩 읽어옴)
  {
    printf("%c", data); // 한글자씩 찍기(출력버퍼때문에 0.05초씩 멈추면서 계속쌓임, 개행문자 만나면 출력하는 메커니즘 그래서 한줄씩 출력보임)
    fflush(stdout);     // 한글자씩 보이는 효과 보여줄려고
    delay(50);          // 0.05초 멈추기
  }

  while (kbhit()) // 입력이 있는지 없는지 확인하는 함수 즉 입력버퍼가 차있으면 계속 실행되다가 없으면 실행안되서 뭘쳤든 버퍼를 깨끗하게 비워줌
  {
    getchar(); // 입력버퍼 비우기, 스토리 중간에 들어간 입력들을 비워줘서 사용자가 다읽고 넘길수있도록, 윈도우는 kbhit이 버퍼를 안거쳐서
  }

  getch(); // 사용자가 다읽을때까지 기다리고 입력받으면 넘기기

  clrscr();
  printf("\n\n\n\n\n");
  printf("\n           ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓");
  printf("\n           ┃                                          ┃");
  printf("\n           ┃                                          ┃");
  printf("\n           ┃            Choose Your Character         ┃");
  printf("\n           ┃                                          ┃");
  printf("\n           ┃                 1. Amazon                ┃");
  printf("\n           ┃                 2. Sorceress             ┃");
  printf("\n           ┃                 3. Necromancer           ┃");
  printf("\n           ┃   Press Input number:                    ┃");
  printf("\n           ┃                                          ┃");
  printf("\n           ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛");
  while (1)
  {
    gotoxy(37, 15);
    printf("                "); // 이전 입력 지우기
    gotoxy(37, 15);

    if (scanf("%d", &ch) != 1)
    {
      int c;
      while ((c = getchar()) != '\n' && c != EOF)
        ;
      printf("\n\n\n숫자만 입력하세요. \n<Enter>");
      getch();
      continue; // 다시 입력 받기
    }

    for (int c = 0; (c = getchar()) != '\n' && c != EOF;)
      ; // 입력버퍼 비우기

    // 범위 체크
    if (ch < 1 || ch > 3)
    {
      printf("\n\n\n1~3 숫자를 입력하세요 \n<Enter>");
      getch();
      continue; // 다시 입력 받기
    }

    // 유효한 입력이면 탈출
    break;
  }
  user.gold = 0;
  if (ch == 1)
  {
    strcpy(user.name, "Amazon");                       // 캐릭터 이름 넣기
    user.cs = 1;                                       // 캐릭터 종류
    user.lv = 1;                                       // 캐릭터 초기레벨
    user.nhp = user.hp = my_random(28) + 25;           // 랜덤 체력 25 - 53사이로 캐릭터 생성
    user.nmp = user.mp = my_random(15) + 5;            // 랜덤 마나
    user.attack = my_random(8) + 10;                   // 랜덤 공격력
    user.exp = my_random(8 * user.lv * user.lv) + 100; // 랜덤 경험치 경험치는 왜 랜덤으로 처음에 주지 0부터 시작해야 맞지않나?
    user.defence = 0;                                  // 방어력 0
    user.wh = 100;                                     // 겜진행위해 한번만 바꿀게요                                       // 퀘스트 어디까지 도전가능한지 1을깨야 2가 가능함
  }
  if (ch == 2)
  {
    strcpy(user.name, "Sorceress");
    user.cs = 2;
    user.lv = 1;
    user.nhp = user.hp = my_random(20) + 10;
    user.nmp = user.mp = my_random(20) + 30;
    user.attack = my_random(8) + 5;
    user.exp = my_random(8 * user.lv * user.lv) + 100;
    user.defence = 0;
    user.wh = 1;
  }

  if (ch == 3) // 1-3입력 이외 입력을 제한하거나 하는 방식이 좋겠음, 아니면 쓰레기값(아무 주소로 인지됨) 접근하여 segement falut error를 발생시킴
  {
    strcpy(user.name, "Necromancer");
    user.cs = 3;
    user.lv = 1;
    user.nhp = user.hp = my_random(20) + 15;
    user.nmp = user.mp = my_random(20) + 25;
    user.attack = my_random(8) + 7;
    user.exp = my_random(8 * user.lv * user.lv) + 100;
    user.defence = 0;
    user.wh = 1;
  }
  user.gold = 50000; // 골드 기본 500 시작 ,겜진행 위해 잠깐바꿈
  for (i = 0; i < 8; i++)
    user.item[i] = 0; // 아이템 없이 시작
  fclose(fp0);        // 파일을 열었으면 닫아야함 자원반환(메모리(파일 버퍼), 파일 디스크립터(os가 파일을 추적하는데 사용하는 테이블,표))
  return;
}
void set() // 몬스터가 죽을경우 얻는 골드 경험치를 보여주고 경험치가 레벨업 조건 되면 사용자의 능력치를 올려줌
{

  // int re; // re는 안씀 왜 있지?
  int input;
  randomize();
  while (1)
  {
    clrscr();
    if (monster.nhp <= 0)
    {
      printf("\n 캬오~~凸 우케케케케케 꾸르르르르 끄억");

      printf("\n 당신은 %d 만큼의 골드와 %d 만큼의 경험치를 얻습니다", monster.gold, monster.exp);
      getch();
      user.exp -= monster.exp;
      user.gold += monster.gold;
      l_m--;
      if (user.exp <= 0)
      {
        clrscr();
        textcolor(15);
        printf("\n Level Up!");

        switch (user.cs)
        {
        case 1:
          user.attack += my_random(1) + 1;
          user.nmp = user.mp += my_random(4);
          user.nhp = user.hp += my_random(5);
          user.exp = my_random(80 * user.lv) + 100;
          break;
        case 2:
          user.attack += my_random(1);
          user.nmp = user.mp += my_random(9);
          user.nhp = user.hp += my_random(3);
          user.exp = my_random(80 * user.lv) + 100;
          break;
        case 3:
          user.attack += my_random(2);
          user.nmp = user.mp += my_random(7);
          user.nhp = user.hp += my_random(8);
          user.exp = my_random(80 * user.lv) + 100;
          break;
        }
        user.lv++;
        getch();
      }

      break;
    }
    if (user.nhp <= 0)
    {
      printf("\n 으억! 이렇게 당하다니 이세계의 미래는.....");
      getch();
      clrscr();
      printf("\n Game Over");
      getch();
      exit(0); // 비정상적 종료코드
    }
    textcolor(15);
    gotoxy(1, 1);
    printf("                               ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓");
    gotoxy(1, 2);
    printf("   1.Melee Attack              ┃   Name: %12s       %10s    ┃", user.name, monster.name);
    gotoxy(1, 3);
    printf("   2.Magic                     ┃   Lev :   %3d              %3d           ┃", user.lv, monster.lv);
    gotoxy(1, 4);
    printf("   3.Eat potion                ┃   H  P: %4d/%4d        %4d/%4d       ┃", user.nhp, user.hp, monster.nhp, monster.hp);
    gotoxy(1, 5);
    printf("   4.Run Away                  ┃   M  P: %4d/%4d        %4d/%4d       ┃", user.nmp, user.mp, monster.nmp, monster.mp);
    gotoxy(1, 6);
    printf("                               ┃   Att : %4d~%4d        %4d~%4d       ┃", user.attack - 2, user.attack + 2, monster.attack - 2, monster.attack + 2); // 몬스터 -2 +2??
    gotoxy(1, 7);
    printf("                               ┃   Def :  %4d             %4d           ┃", user.defence, monster.defence);
    gotoxy(1, 8);
    printf("                               ┃   EXP :  %5d           %5d           ┃", user.exp, monster.exp);
    gotoxy(1, 9);
    printf("                               ┃   Gold:                  %5d           ┃", monster.gold);
    gotoxy(1, 10);
    printf("                               ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛  ");
    gotoxy(30, 11);
    printf("Leave Monster: %d", l_m);
    gotoxy(1, 11);
    printf("Battle Order(1~4): ");
    if (scanf("%d", &input) != 1)
    {
      int c;
      while ((c = getchar()) != '\n' && c != EOF)
        ;
      printf("\n\n\n숫자만 입력하세요. \n<Enter>");
      getch();
      continue; // 다시 입력 받기
    }
    for (int c = 0; (c = getchar()) != '\n' && c != EOF;)
      ; // 입력버퍼 비우기
    if (input < 1 || input > 4)
      continue;
    switch (input)
    {
    case 1:
      M_A();
      break;
    case 2:
      Mg();
      if (cancel == 1) // Mg에서 캔슬을 했다면, 전역변수 cancel을 선언하여 취소했는지 확인, char로 메모리 낭비 최소화
      {
        cancel = 0; // 캔슬해서 다시 돌아왔으니 초기 상태처럼 캔슬안한것처럼 만들어줌 , 원복
        continue;   // 다시 기회를 줌 원래 기존 코드처럼, 취소했을경우 다른 선택할수있또록함
      }
      else
      {
        break; // 캔슬 안했다면 정상종료 마법을 사용한것이므로
      }
    case 3:
      Potion();
      break;
    case 4:
      printf("당신은 사악한 힘을 이기지 못하고 도망쳤다... <Enter>");
      getch();
      run = 1; // 전역변수를 통해 도망쳤다는거 표시
      return;  // 여기서 끝났다는걸 명확히하기위해 딱히 필요는없을듯      return;   // 여기서 끝났다는걸 명확히하기위해 딱히 필요는없을듯
    }
  }
  return;
}
void Q1_1()
{
  int i;
  if (user.lv >= 16) // 16렙 되면 초보자 퀘스트는 더이상 못깨게 만듬
  {
    printf("\n당신은 레벨이 높아 더이상 출입 불가능합니다.<Enter>");
    getch();
    return;
  }
  clrscr();
  monster.lv = 1;
  l_m = 29;
  for (i = 0; i < 10; i++)
  {
    strcpy(monster.name, "Skel_Hasu");
    monster.nhp = monster.hp = my_random(7) + 10;
    monster.attack = my_random(4) + 3;
    monster.nmp = monster.mp = my_random(7) + 1;
    monster.exp = my_random(4) + 1;
    monster.gold = my_random(6) + 1;
    monster.defence = 0;
    if (run == 1)
    {
      run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
      return;
    }
    else
      set(); // 도망친게 아니라면 계속 진행
  }
  for (i = 0; i < 10; i++)
  {
    strcpy(monster.name, "Skel_Mid");
    monster.mp = monster.nmp = monster.nhp = monster.hp = my_random(14) + 7;
    monster.attack = my_random(5) + 2;
    monster.gold = my_random(5) + 3;
    monster.defence = 2;
    monster.exp = my_random(5) + 1;
    if (run == 1)
    {
      run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
      return;
    }
    else
      set(); // 도망친게 아니라면 계속 진행
  }
  for (i = 0; i < 9; i++)
  {
    strcpy(monster.name, "Skel_Gosu");
    monster.mp = monster.nmp = monster.nhp = monster.hp = my_random(20) + 9;
    monster.attack = my_random(1) + 3;
    monster.gold = my_random(3) + 1;
    monster.defence = 3;
    monster.exp = my_random(7) + 2;
    if (run == 1)
    {
      run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
      return;
    }
    else
      set(); // 도망친게 아니라면 계속 진행
  }
  clrscr();
  printf("\n 뽀너스: Light Healing Potion +1");
  user.item[0] += 1;
  getch();
  monster.lv = 3;
  strcpy(monster.name, "Skel_Boss");
  monster.mp = monster.nmp = monster.nhp = monster.hp = my_random(5) + 60;
  monster.attack = my_random(4) + 5;
  monster.gold = my_random(7) + 1;
  monster.defence = 1;
  monster.exp = my_random(35) + 7;
  if (run == 1)
  {
    run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
    return;
  }
  else
    set(); // 도망친게 아니라면 계속 진행
  if (user.wh == 1)
    user.wh++;
  return;
}
void Q1_2()
{
  l_m = 1;
  monster.lv = 3;
  monster.mp = monster.nmp = monster.nhp = monster.hp = my_random(10) + 150;
  strcpy(monster.name, "Iron_Fish");
  monster.attack = my_random(5) + 5;
  monster.gold = my_random(7) + 50;
  monster.defence = 2;
  monster.exp = my_random(7) + 22;
  if (run == 1)
  {
    run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
    return;
  }
  else
    set(); // 도망친게 아니라면 계속 진행
  monster.lv = 8;
  monster.mp = monster.nmp = monster.nhp = monster.hp = my_random(40) + 210;
  strcpy(monster.name, "Gold_Fish");
  monster.attack = my_random(6) + 5;
  monster.gold = my_random(7) + 45;
  monster.defence = 6;
  monster.exp = my_random(8) + 30;
  if (run == 1)
  {
    run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
    return;
  }
  else
    set(); // 도망친게 아니라면 계속 진행
  if (user.wh == 2)
    user.wh++;
  return;
}

void Q1_3()
{

  l_m = 0;
  monster.lv = 10;
  strcpy(monster.name, "Saladin");
  monster.attack = my_random(7) + 4;
  monster.mp = monster.nmp = monster.nhp = monster.hp = my_random(70) + 250;
  monster.gold = 100;
  monster.defence = 3;
  monster.exp = my_random(37) + 45;
  if (run == 1)
  {
    run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
    return;
  }
  else
    set(); // 도망친게 아니라면 계속 진행
  if (user.wh == 3)
    user.wh++;
  return;
}

void Q1_4()
{
  int i;
  monster.lv = 12;
  l_m = 2;
  for (i = 0; i < 2; i++)
  {
    strcpy(monster.name, "케인똘마니");
    monster.attack = my_random(6) + 10;
    monster.mp = monster.nmp = monster.nhp = monster.hp = my_random(50) + 150;
    monster.gold = 50;
    monster.defence = 0;
    monster.exp = my_random(6) + 14;
    if (run == 1)
    {
      run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
      return;
    }
    else
      set(); // 도망친게 아니라면 계속 진행
    // l_m = l_m;//??이거 왜있지?
  }
  strcpy(monster.name, "데까드케인");
  monster.attack = my_random(6) + 4;
  monster.mp = monster.nmp = monster.nhp = monster.hp = my_random(60) + 400;
  monster.gold = 60;
  monster.defence = 5;
  monster.exp = my_random(70) + 37;
  if (run == 1)
  {
    run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
    return;
  }
  else
    set(); // 도망친게 아니라면 계속 진행
  if (user.wh == 4)
    user.wh++;
  return;
}

void Q1_5()
{
  int i;
  l_m = 10;
  monster.lv = 11;
  // monster.lv = 11;//몬스터 레벨을 두번설정해서 주석처리
  for (i = 0; i < 3; i++)
  {
    strcpy(monster.name, "각목사나이");
    monster.attack = my_random(6) + 2;
    monster.mp = monster.nmp = monster.nhp = monster.hp = my_random(60) + 100;
    monster.gold = 10;
    monster.defence = 1;
    monster.exp = my_random(7) + 10;
    if (run == 1)
    {
      run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
      return;
    }
    else
      set(); // 도망친게 아니라면 계속 진행
  }
  for (i = 0; i < 4; i++)
  {
    strcpy(monster.name, "사시미군단");
    monster.attack = my_random(6) + 15;
    monster.mp = monster.nmp = monster.nhp = monster.hp = my_random(20) + 10;
    monster.gold = 30;
    monster.defence = 2;
    monster.exp = my_random(7) + 10;
    if (run == 1)
    {
      run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
      return;
    }
    else
      set(); // 도망친게 아니라면 계속 진행
  }
  for (i = 0; i < 3; i++)
  {
    strcpy(monster.name, "장관급부하");
    monster.attack = my_random(6) + 11;
    monster.mp = monster.nmp = monster.nhp = monster.hp = my_random(30) + 70;
    monster.gold = 10;
    monster.defence = 4;
    monster.exp = my_random(7) + 20;
    if (run == 1)
    {
      run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
      return;
    }
    else
      set(); // 도망친게 아니라면 계속 진행
  }
  if (user.wh == 5)
    user.wh++;
  return;
}
void Q1_6()
{
  if (user.wh > 6)
  {
    printf("\n 보스급 스테이지는 한번 이상 클리어가 불가능 합니다");
    getch();
    return;
  }
  clrscr();
  printf("\nAnddaerial: 니가 내 아그들 건드렸냐?");
  delay(1200);
  printf("\n%s: 그래 어쩔래? 니가 보태준거 있냐?", user.name);
  delay(1200);
  printf("\nAnddaerial: 없다. 죽고 싶냐 말투가 그게 머냐?");
  delay(1200);
  printf("\n%s: 후훗.. 간이 배밖으로 나왔나 보군 없애주마!!", user.name);
  delay(1200);
  printf("\nAnddaerial: 레벨도 %d 밖에 안되는 주제에 내 레벨은 %d 다!!", user.lv, monster.lv = user.lv + 10);
  delay(1200);
  printf("\n%s: 헉... 그래도 승부다!! -.-;; \n <Enter> ", user.name);
  getch();
  // getch();//왜 두개지? 엔터한번만 치고 넘어가면되지

  l_m = 0;
  strcpy(monster.name, "안때리얼");
  monster.attack = my_random(6) + 14;
  monster.mp = monster.nmp = monster.nhp = monster.hp = my_random(300) + 770;
  monster.gold = 10;
  monster.defence = 3;
  monster.exp = my_random(400) + 200;
  if (run == 1)
  {
    run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
    return;
  }
  else
    set(); // 도망친게 아니라면 계속 진행
  if (user.wh == 6)
    user.wh++;
  return;
}

void Q2_1()
{
  monster.lv = 12;
  l_m = 5;
  strcpy(monster.name, "Turtle_1");
  monster.attack = my_random(20) + 6;
  monster.mp = monster.nmp = monster.nhp = monster.hp = my_random(100) + 150;
  monster.gold = my_random(50) + 50;
  monster.defence = 8;
  monster.exp = my_random(30) + 6;
  if (run == 1)
  {
    run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
    return;
  }
  else
    set(); // 도망친게 아니라면 계속 진행
  strcpy(monster.name, "Turtle_2");
  monster.attack = my_random(20) + 6;
  monster.mp = monster.nmp = monster.nhp = monster.hp = my_random(100) + 150;
  monster.gold = my_random(50) + 50;
  monster.defence = 6;
  monster.exp = my_random(30) + 6;
  if (run == 1)
  {
    run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
    return;
  }
  else
    set(); // 도망친게 아니라면 계속 진행
  strcpy(monster.name, "Turtle_3");
  monster.attack = my_random(20) + 6;
  monster.mp = monster.nmp = monster.nhp = monster.hp = my_random(100) + 150;
  monster.gold = my_random(50) + 50;
  monster.defence = 7;
  monster.exp = my_random(30) + 6;
  if (run == 1)
  {
    run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
    return;
  }
  else
    set(); // 도망친게 아니라면 계속 진행
  strcpy(monster.name, "Turtle_4");
  monster.attack = my_random(20) + 6;
  monster.mp = monster.nmp = monster.nhp = monster.hp = my_random(100) + 150;
  monster.gold = my_random(50) + 50;
  monster.defence = 4;
  monster.exp = my_random(30) + 6;
  if (run == 1)
  {
    run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
    return;
  }
  else
    set(); // 도망친게 아니라면 계속 진행
  strcpy(monster.name, "Turtle_5");
  monster.attack = my_random(30) + 6;
  monster.mp = monster.nmp = monster.nhp = monster.hp = my_random(100) + 150;
  monster.gold = my_random(30) + 10;
  monster.defence = 5;
  monster.exp = my_random(50) + 20;
  if (run == 1)
  {
    run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
    return;
  }
  else
    set(); // 도망친게 아니라면 계속 진행
  strcpy(monster.name, "동상 단군");
  monster.attack = my_random(10) + 16;
  monster.mp = monster.nmp = monster.nhp = monster.hp = my_random(100) + 250;
  monster.gold = my_random(50) + 150;
  monster.defence = 9;
  monster.exp = my_random(40) + 40;
  if (run == 1)
  {
    run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
    return;
  }
  else
    set(); // 도망친게 아니라면 계속 진행

  if (user.wh == 7)
    user.wh++;
  return;
}
void Q2_2()
{
  monster.lv = 13; // 몬스터 레벨이없음
  l_m = 4;
  strcpy(monster.name, "GoldHamster");
  monster.attack = my_random(20) + 8;
  monster.mp = monster.nmp = monster.nhp = monster.hp = my_random(100) + 150;
  monster.gold = my_random(50) + 10;
  monster.defence = 7;
  monster.exp = my_random(40) + 8;
  if (run == 1)
  {
    run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
    return;
  }
  else
    set(); // 도망친게 아니라면 계속 진행
  strcpy(monster.name, "Jangarian");
  monster.attack = my_random(20) + 10;
  monster.mp = monster.nmp = monster.nhp = monster.hp = my_random(100) + 250;
  monster.gold = my_random(50) + 10;
  monster.defence = 4;
  monster.exp = my_random(30) + 5;
  if (run == 1)
  {
    run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
    return;
  }
  else
    set(); // 도망친게 아니라면 계속 진행
  strcpy(monster.name, "기니피그");
  monster.attack = my_random(20) + 6;
  monster.mp = monster.nmp = monster.nhp = monster.hp = my_random(100) + 150;
  monster.gold = my_random(50) + 50;
  monster.defence = 6;
  monster.exp = my_random(30) + 10;
  if (run == 1)
  {
    run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
    return;
  }
  else
    set(); // 도망친게 아니라면 계속 진행
  strcpy(monster.name, "~시궁쥐~");
  monster.attack = my_random(46) + 16;
  monster.mp = monster.nmp = monster.nhp = monster.hp = my_random(100) + 350;
  monster.gold = my_random(50) + 10;
  monster.defence = 3;
  monster.exp = my_random(40) + 40;
  if (run == 1)
  {
    run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
    return;
  }
  else
    set(); // 도망친게 아니라면 계속 진행
  if (user.wh == 8)
    user.wh++;
  return;
}
void Q2_3()
{
  monster.lv = 14; // 몬스터 레벨이없음
  l_m = 4;
  strcpy(monster.name, "Boradolei");
  monster.attack = my_random(36) + 16;
  monster.mp = monster.nmp = monster.nhp = monster.hp = my_random(100) + 350;
  monster.gold = my_random(50) + 10;
  monster.defence = 8;
  monster.exp = my_random(40) + 30;
  if (run == 1)
  {
    run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
    return;
  }
  else
    set(); // 도망친게 아니라면 계속 진행
  strcpy(monster.name, "Ddubi");
  monster.attack = my_random(36) + 16;
  monster.mp = monster.nmp = monster.nhp = monster.hp = my_random(100) + 350;
  monster.gold = my_random(50) + 10;
  monster.defence = 4;
  monster.exp = my_random(40) + 30;
  if (run == 1)
  {
    run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
    return;
  }
  else
    set(); // 도망친게 아니라면 계속 진행
  strcpy(monster.name, "NaNa");
  monster.attack = my_random(36) + 16;
  monster.mp = monster.nmp = monster.nhp = monster.hp = my_random(100) + 350;
  monster.gold = my_random(50) + 10;
  monster.defence = 4;
  monster.exp = my_random(40) + 30;
  if (run == 1)
  {
    run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
    return;
  }
  else
    set(); // 도망친게 아니라면 계속 진행
  strcpy(monster.name, "Bo");
  monster.attack = my_random(36) + 16;
  monster.mp = monster.nmp = monster.nhp = monster.hp = my_random(100) + 350;
  monster.gold = my_random(50) + 10;
  monster.defence = 3;
  monster.exp = my_random(40) + 30;
  if (run == 1)
  {
    run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
    return;
  }
  else
    set(); // 도망친게 아니라면 계속 진행
  strcpy(monster.name, "BabyOfSun");
  monster.attack = my_random(10) + 8;
  monster.mp = monster.nmp = monster.nhp = monster.hp = my_random(100) + 1550;
  monster.gold = my_random(500) + 100;
  monster.defence = 6;
  monster.exp = my_random(40) + 130;
  if (run == 1)
  {
    run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
    return;
  }
  else
    set();          // 도망친게 아니라면 계속 진행
  if (user.wh == 9) // 이거는 퀘스트 올라가는게 없어서 추가 깼으면 다음거 도전 기회 줘야함
    user.wh++;
  return;
}
void Q2_4()
{
  monster.lv = 15; // 몬스터 레벨이없음 이것도 나중에 난이도 조정...
  l_m = 2;
  strcpy(monster.name, "리신");
  monster.attack = my_random(25) + 15;                                        // 공격력 : 15~39 랜덤
  monster.mp = monster.nmp = monster.hp = monster.nhp = my_random(200) + 300; // HP/MP:300~499
  monster.gold = my_random(80) + 60;                                          // 처치 시 60~139골드
  monster.defence = 6;
  monster.exp = my_random(50) + 80; // 처치 시 경험치 80~129
  if (run == 1)
  {
    run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
    return;
  }
  else
    set(); // 도망친게 아니라면 계속 진행                          // 몬스터 정보 내부데이터에 적용

  strcpy(monster.name, "야스오");
  monster.attack = my_random(28) + 18;
  monster.mp = monster.nmp = monster.hp = monster.nhp = my_random(220) + 350;
  monster.gold = my_random(90) + 70;
  monster.defence = 5;
  monster.exp = my_random(60) + 90;
  if (run == 1)
  {
    run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
    return;
  }
  else
    set(); // 도망친게 아니라면 계속 진행

  strcpy(monster.name, "징크스");
  monster.attack = my_random(30) + 25;
  monster.mp = monster.nmp = monster.hp = monster.nhp = my_random(250) + 400;
  monster.gold = my_random(100) + 800;
  monster.defence = 4;
  monster.exp = my_random(70) + 100;
  if (run == 1)
  {
    run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
    return;
  }
  else
    set();           // 도망친게 아니라면 계속 진행
  if (user.wh == 10) // 이거는 퀘스트 올라가는게 없어서 추가 깼으면 다음거 도전 기회 줘야함
    user.wh++;
  return;
}
void Q2_5()
{
  monster.lv = 16; // 몬스터 레벨이없음 이것도 나중에 난이도 조정...
  l_m = 2;
  strcpy(monster.name, "미화원1");
  monster.attack = my_random(32) + 22;
  monster.mp = monster.nmp = monster.hp = monster.nhp = my_random(280) + 450;
  monster.gold = my_random(110) + 90;
  monster.defence = 7;
  monster.exp = my_random(80) + 110;
  if (run == 1)
  {
    run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
    return;
  }
  else
    set(); // 도망친게 아니라면 계속 진행

  strcpy(monster.name, "미화원2");
  monster.attack = my_random(35) + 24;
  monster.mp = monster.nmp = monster.hp = monster.nhp = my_random(300) + 500;
  monster.gold = my_random(120) + 110;
  monster.defence = 8;
  monster.exp = my_random(90) + 120;
  if (run == 1)
  {
    run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
    return;
  }
  else
    set(); // 도망친게 아니라면 계속 진행

  strcpy(monster.name, "미화원3");
  monster.attack = my_random(38) + 26;
  monster.mp = monster.nmp = monster.hp = monster.nhp = my_random(320) + 550;
  monster.gold = my_random(130) + 110;
  monster.defence = 9;
  monster.exp = my_random(100) + 130;
  if (run == 1)
  {
    run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
    return;
  }
  else
    set();           // 도망친게 아니라면 계속 진행
  if (user.wh == 11) // 이거는 퀘스트 올라가는게 없어서 추가 깼으면 다음거 도전 기회 줘야함
    user.wh++;
  return;
}
void Q2_6()
{
  if (user.wh > 12)
  {
    printf("\n 보스급 스테이지는 한번 이상 클리어가 불가능 합니다");
    getch();
    return;
  }
  monster.lv = 17; // 몬스터 레벨이없음 이것도 나중에 난이도 조정...
  l_m = 0;
  strcpy(monster.name, "듀리엘");
  monster.attack = my_random(40) + 30;
  monster.mp = monster.nmp = monster.hp = monster.nhp = my_random(400) + 1200;
  monster.gold = my_random(500) + 500;
  monster.defence = 10;
  monster.exp = my_random(250) + 500;

  printf("\n차가운 기운이 감도는 분수광장에 거대한 존재가 나타났다!\n");
  printf("듀리엘: ‘이곳은 나의 요새이다... 네가 감히 나를 깨웠구나!’\n\n");
  getch();

  if (run == 1)
  {
    run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
    return;
  }
  else
    set(); // 도망친게 아니라면 계속 진행

  printf("\n듀리엘이 쓰러졌다!\n");
  printf("분수광장의 봉인이 해제되고, 상남에는 다시 평화가 찾아왔다.\n");
  getch();
  if (user.wh == 12) // 이거는 퀘스트 올라가는게 없어서 추가 깼으면 다음거 도전 기회 줘야함
    user.wh++;
  return;
}
void Q3_1() // 몬스터 이름 10칸 맞춰야함 표시하는 칸이 10칸만 고려해서....아니면 밀린다
{
  monster.lv = 18; // 몬스터 레벨이없음 이것도 나중에 난이도 조정...
  l_m = 3;
  int i;
  for (i = 0; i < 3; i++)
  {

    strcpy(monster.name, "danso skel"); // 아놔 난이도 조정 어캐하지 좀씩 올려야하는데... 10칸맞추려고 어거지로...
    monster.attack = my_random(35) + 20;
    monster.mp = monster.nmp = monster.nhp = monster.hp = my_random(300) + 600;
    monster.gold = my_random(120) + 100;
    monster.defence = 7;
    monster.exp = my_random(90) + 120;
    if (run == 1)
    {
      run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
      return;
    }
    else
      set(); // 도망친게 아니라면 계속 진행
  }

  strcpy(monster.name, "최윤덕  상"); // 아놔 난이도 조정 어캐하지 좀씩 올려야하는데...
  monster.attack = my_random(40) + 25;
  monster.mp = monster.nmp = monster.nhp = monster.hp = my_random(400) + 900;
  monster.gold = my_random(200) + 180;
  monster.defence = 9;
  monster.exp = my_random(120) + 180;
  if (run == 1)
  {
    run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
    return;
  }
  else
    set(); // 도망친게 아니라면 계속 진행

  if (user.wh == 13)
    user.wh++;

  return;
}
void Q3_2()
{
  l_m = 3;
  monster.lv = 19;                    // 몬스터 레벨이없음 이것도 나중에 난이도 조정...
  strcpy(monster.name, "비만  둘기"); // 아놔 난이도 조정 어캐하지 좀씩 올려야하는데...
  monster.attack = my_random(35) + 20;
  monster.mp = monster.nmp = monster.nhp = monster.hp = my_random(360) + 750;
  monster.gold = my_random(130) + 120;
  monster.defence = 9;
  monster.exp = my_random(100) + 140;
  if (run == 1)
  {
    run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
    return;
  }
  else
    set();                            // 도망친게 아니라면 계속 진행
  strcpy(monster.name, "시라  둘기"); // 아놔 난이도 조정 어캐하지 좀씩 올려야하는데...
  monster.attack = my_random(40) + 24;
  monster.mp = monster.nmp = monster.nhp = monster.hp = my_random(340) + 700;
  monster.gold = my_random(140) + 120;
  monster.defence = 8;
  monster.exp = my_random(110) + 140;
  if (run == 1)
  {
    run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
    return;
  }
  else
    set();                            // 도망친게 아니라면 계속 진행
  strcpy(monster.name, "제트  둘기"); // 아놔 난이도 조정 어캐하지 좀씩 올려야하는데...
  monster.attack = my_random(42) + 26;
  monster.mp = monster.nmp = monster.nhp = monster.hp = my_random(360) + 700;
  monster.gold = my_random(140) + 120;
  monster.defence = 8;
  monster.exp = my_random(120) + 150;
  if (run == 1)
  {
    run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
    return;
  }
  else
    set();                        // 도망친게 아니라면 계속 진행
  strcpy(monster.name, "프록시"); // 아놔 난이도 조정 어캐하지 좀씩 올려야하는데...
  monster.attack = my_random(48) + 30;
  monster.mp = monster.nmp = monster.nhp = monster.hp = my_random(400) + 850;
  monster.gold = my_random(250) + 220;
  monster.defence = 9;
  monster.exp = my_random(150) + 200;
  if (run == 1)
  {
    run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
    return;
  }
  else
    set(); // 도망친게 아니라면 계속 진행

  if (user.wh == 14)
    user.wh++;

  return;
}
void Q3_3()
{
  l_m = 0;
  monster.lv = 20;                    // 몬스터 레벨이없음 이것도 나중에 난이도 조정...
  strcpy(monster.name, "까마  깡패"); // 아놔 난이도 조정 어캐하지 좀씩 올려야하는데...//한글이라 맞추려고
  monster.attack = my_random(50) + 32;
  monster.mp = monster.nmp = monster.nhp = monster.hp = my_random(550) + 1000;
  monster.gold = my_random(300) + 300;
  monster.defence = 10;
  monster.exp = my_random(170) + 260;
  if (run == 1)
  {
    run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
    return;
  }
  else
    set(); // 도망친게 아니라면 계속 진행

  if (user.wh == 15)
    user.wh++;

  return;
}
void Q3_4()
{
  l_m = 3; // 남은 몬스터 떡대냥이 제외 3마리
  strcpy(monster.name, "떡대냥이");
  monster.attack = my_random(48) + 28;
  monster.mp = monster.nmp = monster.hp = monster.nhp = my_random(450) + 1000;
  monster.gold = my_random(220) + 180;
  monster.defence = 10;
  monster.exp = my_random(140) + 200;
  if (run == 1)
  {
    run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
    return;
  }
  else
    set(); // 도망친게 아니라면 계속 진행
  strcpy(monster.name, "개냥이");
  monster.attack = my_random(45) + 26;
  monster.mp = monster.nmp = monster.hp = monster.nhp = my_random(420) + 950;
  monster.gold = my_random(200) + 190;
  monster.defence = 9;
  monster.exp = my_random(140) + 190;
  if (run == 1)
  {
    run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
    return;
  }
  else
    set(); // 도망친게 아니라면 계속 진행
  strcpy(monster.name, "츄르냥이");
  monster.attack = my_random(46) + 27;
  monster.mp = monster.nmp = monster.hp = monster.nhp = my_random(400) + 1000;
  monster.gold = my_random(210) + 175;
  monster.defence = 10;
  monster.exp = my_random(140) + 200;
  if (run == 1)
  {
    run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
    return;
  }
  else
    set(); // 도망친게 아니라면 계속 진행
  strcpy(monster.name, "대장냥이");
  monster.attack = my_random(55) + 30;
  monster.mp = monster.nmp = monster.hp = monster.nhp = my_random(600) + 1200;
  monster.gold = my_random(280) + 250;
  monster.defence = 11;
  monster.exp = my_random(160) + 250;
  if (run == 1)
  {
    run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
    return;
  }
  else
    set(); // 도망친게 아니라면 계속 진행
  if (user.wh == 16)
    user.wh++;
  return;
}
void Q3_5()
{
  l_m = 5; // 오리군단 한마리는 이미 싸우고 있으니 남은 마리수 5마리
  int i;
  for (i = 0; i < 5; i++)
  {
    strcpy(monster.name, "오리군단");
    monster.attack = my_random(50) + 30;
    monster.mp = monster.nmp = monster.hp = monster.nhp = my_random(500) + 1000;
    monster.gold = my_random(230) + 200;
    monster.defence = 10;
    monster.exp = my_random(150) + 220;
    if (run == 1)
    {
      run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
      return;
    }
    else
      set(); // 도망친게 아니라면 계속 진행
  }
  strcpy(monster.name, "백조왕자");
  monster.attack = my_random(60) + 35;
  monster.mp = monster.nmp = monster.hp = monster.nhp = my_random(700) + 1600;
  monster.gold = my_random(350) + 350;
  monster.defence = 12;
  monster.exp = my_random(250) + 300;
  if (run == 1)
  {
    run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
    return;
  }
  else
    set(); // 도망친게 아니라면 계속 진행
  if (user.wh == 17)
    user.wh++;
  return;
}
void Q3_6()
{
  if (user.wh > 18)
  {
    printf("\n 보스급 스테이지는 한번 이상 클리어가 불가능 합니다");
    getch();
    return;
  }
  clrscr();
  printf("\n메피스토: 크하하! 고맙다, 네놈이 놈들을 쓰러뜨리며 모아준 '증오'가...");
  delay(1200);
  printf("\n메피스토: 마침내 나를 깨웠구나!!!");
  delay(1200);
  printf("\n나레이션: 하수구 바닥에서 끔찍한 형상이 솟아오른다.");
  delay(1200);
  printf("\n메피스토: 덤벼보아라 애송아!");
  delay(1200);
  printf("\n%s: 헉!.. 저건 너무 끔찍하잖아.. 그래도 승부다! \n <Enter> ", user.name);
  // getch();//어 왜 getchar()2개지?
  getch();

  l_m = 0;
  strcpy(monster.name, "메피스토");
  monster.attack = my_random(60) + 50;
  monster.mp = monster.nmp = monster.hp = monster.nhp = my_random(1000) + 2000;
  monster.gold = 1500;
  monster.defence = 14;
  monster.exp = my_random(400) + 700;
  if (run == 1)
  {
    run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
    return;
  }
  else
    set(); // 도망친게 아니라면 계속 진행
  if (user.wh == 18)
    user.wh++;
  return;
}
void Q4_1()
{ // act1, 2의 보스를 합침 이름 바꿀시 반영 필요
  clrscr();
  printf("\n안듀리엘 : 죽음조차 우리를 무찌를 수는 없으니");
  delay(1200);
  printf("\n안듀리엘 : 죽음에서 돌아와 더 강력해지고");
  delay(1200);
  printf("\n안듀리엘 : 둘이 합쳐져 완전해진 우리를 이겨봐라!!");
  delay(1200);
  printf("\n%s: 승부다!!\n <Enter> ", user.name);
  // getch();//아니 getch가 왜 2개지?
  getch();
  l_m = 0;
  strcpy(monster.name, "안듀리엘");
  monster.attack = my_random(65) + 50; // 밸런스 한번에 조절할 필요가 있음
  monster.mp = monster.nmp = monster.nhp = monster.hp = my_random(1000) + 2500;
  monster.gold = my_random(1000) + 1500;
  monster.defence = 15;
  monster.exp = my_random(500) + 900;
  if (run == 1)
  {
    run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
    return;
  }
  else
    set(); // 도망친게 아니라면 계속 진행
  if (user.wh == 19)
    user.wh++;
  return;
}
void Q4_2()
{ // act3의 보스 이름을 사용 바꿀시 반영 필요
  clrscr();
  printf("\n각성 메피스토 : 죽음조차 나를 무찌를 수는 없으니");
  delay(1200);
  printf("\n각성 메피스토 : 죽음에서 돌아와 더 강력해지고");
  delay(1200);
  printf("\n각성 메피스토 : 홀로 완전해진 나를 이겨봐라!!");
  delay(1200);
  printf("\n%s: 엥.. 이거 어디서 본거 같은데 어쨋든 승부다!!\n <Enter> ", user.name);
  // getch();//getch가 왜 2개지?
  getch();
  l_m = 0;
  strcpy(monster.name, "각성 메피스토");
  monster.attack = my_random(70) + 50; // 밸런스 한번에 조절할 필요가 있음
  monster.mp = monster.nmp = monster.nhp = monster.hp = my_random(1200) + 2800;
  monster.gold = my_random(1200) + 2000;
  monster.defence = 16;
  monster.exp = my_random(600) + 1100;
  if (run == 1)
  {
    run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
    return;
  }
  else
    set(); // 도망친게 아니라면 계속 진행
  if (user.wh == 20)
    user.wh++;
  return;
}
void Q4_3()
{
  clrscr();
  printf("\n디아블로 : 도대체 얼마나....");
  delay(1200);
  printf("\n디아블로 : 얼마나 나를 방해해야 속이 시원해 지는 것이냐");
  delay(1200);
  printf("\n디아블로 : 더이상을 참아 줄 수가 없다. 너를 해치워주마");
  delay(1200);
  printf("\n%s: 여기까지 와서 질 순 없지 각오해라!!\n <Enter> ", user.name);
  // getch();//왜 getch가 2개지?
  getch();
  l_m = 0;
  strcpy(monster.name, "디아블로");
  monster.attack = my_random(80) + 55; // 밸런스 한번에 조절할 필요가 있음
  monster.mp = monster.nmp = monster.nhp = monster.hp = my_random(1200) + 3500;
  monster.gold = my_random(2000) + 3000;
  monster.defence = 18;
  monster.exp = my_random(800) + 1500;
  if (run == 1)
  {
    run = 0; // 도망쳐서 종료했으면 다시 run = 0으로 바꿔줌
    return;
  }
  else
    set(); // 도망친게 아니라면 계속 진행
  clrscr();
  printf("\n디아블로가 쓰러졌다!");
  delay(1200);
  printf("\n창원의 하수구에 평화가 찾아왔다...");
  delay(1200);
  printf("\n당신은 진정한 영웅이 되었다!");
  delay(1200);
  printf("\n\nThank you for playing!\n <Enter>");
  getch();
  if (user.wh == 21)
    user.wh++;
  return;
}
void M_A() // monster to 평타 attack? 몬스터에게 공격? 몬스터의 방어력을 생각해서
{
  int cr, ud;
  randomize();
  ud = my_random(5) - 2 + user.attack - monster.defence; // 유저가 몬스터에게 입히는 데미지 ?? 아니 -2 +2 랜덤일려면 myrandom(5)해야되는데?
  if (ud < 0)
    ud = 0;

  cr = my_random(40);
  if (cr == 3) // 랜덤 함수 돌려서 3걸리면 크리티컬 터짐
  {
    gotoxy(10, 13);
    printf("풀 파워~! 크리티컬 어택 %d만큼의 데미지!", ud * 3);
    monster.nhp = monster.nhp - (ud * 3); // 현재 데미지의 3배 데미지 넣음
    getch();
  }
  else
  {
    if (ud == 0)
    {
      gotoxy(10, 13);
      printf(" ~~ ㅋㅋ.."); // 몬스터가 데미지 안들어간다고 비웃음
    }
    else
    {
      gotoxy(10, 13);
      printf("당신은 %s에게 물리적인 힘으로 %d만큼의 충격을 가합니다....", monster.name, ud); // 그냥 원래 들어가야할 데미지
      monster.nhp -= ud;
    }
  }
  getch();
  if (monster.nhp > 0)
    h_m(); // 몬스터 턴 유저가 한턴써서 공격함, 몬스터가 살아있으니 몬스터한테 맞아야함
  return;
}
void h_m() // heart monster? 유저의 방어력 고려하여 몬스터에게 데미지 입는거?
{
  int md, s;
  randomize();
  s = my_random(6);                                      // 멘트 다같으면 재미없으니 공격당하는 멘트 6개의 선택지로 좀 재밌게만든듯
  md = my_random(5) - 2 + monster.attack - user.defence; // 몬스터에게 입는 데미지, myrandom(4)하면 -2 - +1까지라서 5로 바꿈 -2 +2 범위 유지할려고
  if (md <= 0)
    md = 1;

  printf("\n");
  switch (s)
  {
  case 0:
    printf("당신은 %s에게 명치를 가격 당하면서 %d 만큼의 충격을 받습니다...", monster.name, md);
    break;
  case 1:
    printf("%s가 당신의 목에 올라타 순식간에 목을 뒤로 꺽으면서 %d의 충격을 가합니다..", monster.name, md);
    break;
  case 2:
    printf("%s가 잔상을 남기며 사라지며 순식간에 앞으로 다가와 두 눈을 손가락으로 강력하게 찌르면서 %d의 데미지를 줍니다..", monster.name, md);
    break;
  case 3:
    printf("%s의 분신 3개가 나타나 각각 머리 가슴 배 를 구타하고 사라지며 %d만큼의 데미지를 줍니다..", monster.name, md);
    break;
  case 4:
    printf("무시무시한 %s의 손등이 번개같이 당신의 목 뒤를 후려 갈기면서 %d만큼의 데미지를 줍니다..", monster.name, md);
    break;
  case 5:
    printf("%s의 잔인한 죽음의 손길이 당신의 죽음을 재촉합니다..순식간에 %d만큼의 엄청난 충격이 몸으로 흡수됩니다...", monster.name, md * 2);
    md = md * 2;
    break;
  }
  user.nhp -= md;
  getch();
  return;
}
void Mg() // 몬스터에게 입히는 마법 공격을 선택하고 데미지 입히기
{
  // int xx;//안쓰는 변수
  int bonus, w, in, i, s = 0;
  gotoxy(1, 13);
  printf("     Can Private Magic: \n ");
  printf("\n━━━━━━━━━━━━━━━━━━━━━━━━┳━━━━━━━━━━━━━━┳━━━━━━━━━━┳━━━━━━━━━━━━━━");
  for (i = 0; i < 8; i++)
  {
    if (magic[i].lv <= user.lv)
    {
      printf("\n%2d.NAME: %12s   ┃ Damage: %3d  ┃ Mp: %3d  ┃  Level: %3d", s + 1, magic[i].name, magic[i].power, magic[i].ump, magic[i].lv);
      s++;
    }
  }
  printf("\n━━━━━━━━━━━━━━━━━━━━━━━━┻━━━━━━━━━━━━━━┻━━━━━━━━━━┻━━━━━━━━━━━━━━");
xx: // goto문으로 다시 입력 받음
  printf("\n0.Cancel ,Magic Order(1~%d):", s);
  if (scanf("%d", &in) != 1)
  {
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
      ;
    printf("\n\n\n숫자만 입력하세요. \n<Enter>");
    getch();
    goto xx; // 다시 입력 받기
  }
  for (int c = 0; (c = getchar()) != '\n' && c != EOF;)
    ; // 입력버퍼 비우기

  if (in < 0 || in > s || magic[in - 1].ump > user.nmp)
    goto xx; // 유저가 선택범위 벗어나거나 마나 딸려서 안될때 다시 입력 받으려고
  if (in == 0)
  {
    cancel = 1;                                  // 캔슬 했음
    printf("\n 그런것은 불가능 합니다.<Enter>"); //??왜 불가능하지? 유저가 마법 취소하는건데 멘트이상하네 불가능한데 다시 선택할수있는건 진짜 뭐지
    getch();
    // set();//이러면 set에서 set을 또부르는 꼴, 재귀 오버플로우 위험
    return; // 리턴을 통해 mg를 종료하고 set재귀 패턴을 없앰
  }
  else
  {
    w = my_random(3); // 캐릭터 따라서 마법의 보너스 스탯이 달라짐 마법 특화캐는 더 데미지 줄수있게하는듯
    if (user.cs == 1)
      bonus = my_random(magic[in - 1].power + user.lv * 4);
    if (user.cs == 2)
      bonus = my_random(magic[in - 1].power + user.lv * 8);
    if (user.cs == 3)
      bonus = my_random(magic[in - 1].power + user.lv * 6);
    switch (w) // 캐릭터 따라서 마법쓸때 멘트도 다름
    {
    case 0:
      textcolor(15);
      printf("\n 피에 굶주린 자들이여 성스러운 %s 를 받아라~~~", magic[in - 1].name);
      break;
    case 1:
      textcolor(15);
      printf("\n 나의 주먹을 맛 보아라~~~~%s!!!!", magic[in - 1].name);
      break;
    case 2:
      textcolor(15);
      printf("\n %s!!! 하핫 아프지? ", magic[in - 1].name);
      break;
    }
    printf("\n 당신은 %s 에게 %d 만큼의 데미지를 가합니다", monster.name, magic[in - 1].power + bonus);
    monster.nhp -= (magic[in - 1].power + bonus);
    user.nmp -= magic[in - 1].ump;
    getch();
  }
  if (monster.nhp > 0)
    h_m(); // 그다음 턴, 유저 턴 끝남
  return;
}