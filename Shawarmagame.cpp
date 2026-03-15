//加上这一行注释保我运行不出bug

#include <iostream>
#include <conio.h>
#include <windows.h>//下移
#include <ctime>
#include <cstdlib>
using namespace std;
int totalday = 0;
int maketime = 120;
int patience = 40;
int gold = 100;
bool goldPlate = false;
bool AutomaticMeatSlicer = false;
bool hasPancake = false;
bool hasMeat = false;

int pancake = 10;
int meat = 10;
int cucumber = 10;
int sauce = 10;
int tomatosauce = 10;
int paper = 10;
int box = 10;
int cup = 10;
int Ingredients = 10;
int Frenchfries = 10;
int colaSyrup = 10;

int diandian = 0;

bool roll = false;
bool pack = false;
bool give = false;
int perPrice = 20;
int perCola = 10;
int perFries = 5;

//补货的价格
int perpancake = 1;
int permeat = 2;
int percucumber = 2;
int persauce = 1;
int pertomatosauce = 1;
int perpaper = 1;
int perbox = 1;
int percup = 1;
int perIngredients = 1;
int perFrenchfries = 1;
int percolaSyrup = 1;

//补货区
bool hasCutmeat = false;
bool hasCutFries = false;
bool hasFriedfries = false;

//在最下面输出
void gotoboom() {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    COORD cmdPos = { 0, (SHORT)(csbi.dwSize.Y - 1) };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), cmdPos);
}

void showTimeLine(int d, int t, int p, int g) {
    COORD pos = { 0, 0 };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
    cout << "[" << "第" << d << "天" << "]"
        << " | 时间：" << t << "s "
        << "| 顾客耐心 " << p << "s "
        << "| 金币：" << g << endl;
}

void clearLine() {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    int width = csbi.dwSize.X;
    COORD pos = { 0, 0 };
    FillConsoleOutputCharacter(GetStdHandle(STD_OUTPUT_HANDLE), ' ', width, pos, nullptr);
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

void anyKey() {
    gotoboom();
    cout << "按回车键继续！" << endl;
    _getch();
    gotoboom();
    return;
}

//自动清屏
void clearScreen() {
    system("cls");
}

//控制台
void showMenu() {
    clearScreen();
    cout << "沙威玛传奇（控制台版）" << endl;
    cout << "================================" << endl;
    cout << "累计金币：" << gold << endl;
    cout << "进行天数：" << totalday << endl;
    cout << "店铺升级：" << endl;

    if (goldPlate) { cout << "已购买金盘子！卷饼价值增加5！"; }
    else { cout << "未购买金盘子！" << endl; }
    if (AutomaticMeatSlicer) { cout << "已购买自动切肉机！可自动补肉！" << endl; }
    else { cout << "未购买自动切肉机" << endl; }

    cout << "---------------------------------" << endl;
    cout << "1.开始新的一天" << endl;
    cout << "2.购买升级-金盘子（售价100金币，卷饼价值增加5）" << endl;
    cout << "3.购买升级-自动切肉机（售价100金币，可自动补满肉）" << endl;
    cout << "4.花费5个金币可投喂点点狐点点！（点点成长到一定阶段会触发惊喜！）" << endl;
    cout << "5.退出游戏" << endl;
    cout << "---------------------------------" << endl;
    cout << endl;
    cout << "点点的成长值：" << diandian << endl;
    cout << "请输入选项" << endl;
}

//=============================================================
//随机化顾客需求
struct Customer {
    bool wantPancake;
    bool wantMeat;
    bool wantCucumber;
    bool wantSauce;
    bool wantTomatoSauce;
    bool wantFriespan;

    bool wantFries;     // 是否要薯条

    bool wantCola;      // 是否要可乐

    int patience;       // 耐心值（秒）

    bool ordered[10] = { false };//个性化定制
};

//随机数生成顾客定制化需求和卷饼要求
Customer generateCustomer() {
    Customer c;
    c.wantPancake = rand() % 2;  // 50%概率
    c.wantMeat = rand() % 2;
    c.wantCucumber = rand() % 2;
    c.wantFries = rand() % 2;
    c.wantSauce = rand() % 2;
    c.wantTomatoSauce = rand() % 2;
    c.wantFriespan = rand() % 2;
    c.wantCola = rand() % 2;

    if (!c.wantPancake && !c.wantFries && !c.wantCola) {
        int randChoice = rand() % 3;
        if (randChoice == 0)c.wantPancake = true;
        else if (randChoice == 1)c.wantFries = true;
        else c.wantCola = true;
    }

    c.patience = 30 + rand() % 21;  // 30~50秒耐心

    c.ordered[0] = c.wantPancake;
    c.ordered[1] = c.wantMeat;
    c.ordered[2] = c.wantCucumber;
    c.ordered[3] = c.wantFriespan;
    c.ordered[4] = c.wantSauce;
    c.ordered[5] = c.wantTomatoSauce;

    return c;
}
void showCustomer(const Customer& c) {

    if (c.wantPancake) {
        cout << "需要卷饼：";
        cout << "+饼";
        if (c.wantMeat)cout << "+肉";
        if (c.wantCucumber)cout << "+黄瓜";
        if (c.wantFriespan)cout << "+薯条";
        if (c.wantSauce)cout << "+沙司";
        if (c.wantTomatoSauce)cout << "+番茄酱";
        if (!c.wantMeat && !c.wantCucumber && !c.wantSauce && !c.wantTomatoSauce && !c.wantFriespan) {
            cout << "顾客只需要素卷饼！";
        }
    }
    else { cout << "不需要卷饼" << endl; }

    cout << endl;
    cout << "====小吃台====" << endl;
    if (c.wantCola || c.wantFries) {
        cout << "小吃：";
        if (c.wantCola)cout << "可乐 ";
        if (c.wantFries)cout << "薯条 ";
    }
    else { cout << "不需要小吃" << endl; }

}

//顾客卷饼需求是否满足
bool checkPancake(const Customer& c, int step1) {
    if (!c.wantPancake)return false;
    if (c.wantMeat && step1 < 2)return false;
    if (c.wantCucumber && step1 < 3)return false;
    if (c.wantFriespan && step1 < 4)return false;
    if (c.wantSauce && step1 < 5)return false;
    if (c.wantTomatoSauce && step1 < 6)return false;
    return true;
}


//=======================================================

void mainPage(int totalday, int& remaintime, int& remainpatience, int gold, int pancake, int meat,
    int cucumber, int sauce, int tomatosauce, int Ingredients
    , int paper, int box, int cup, int Frenchfries, int colaSyrup, int step1, int step2, int step3, Customer currentCustomer)
{
    cout << "[" << "第" << totalday << "天" << "]" << " " << "|" << " " << " " << " 时间：" << remaintime << "s"" " << "|" << " " << "金币：" << gold << endl;
    cout << "卷饼20金币/个    可乐10金币/杯    薯条5金币/份" << endl;
    cout << "原料价格：" << endl;
    cout << "饼 1金币/个 |肉 2金币/块 |黄瓜 2金币/块 |沙司 1金币/盅 |番茄酱 1金币/盅 |" << endl;
    cout << " 包装纸 1金币 / 张 | 包装盒 1金币 / 个 | 杯子 1金币 / 个 | " << endl;
    cout << "调料 1金币/盅 |薯条原料 1金币/份 |可乐原浆 1金币/盅" << endl;
    cout << "-------------------------------------------------" << endl;
    cout << "顾客耐心：" << remainpatience << endl;
    cout << "----------------------------------------------------" << endl;
    cout << "==[卷饼台]==" << endl;
    showCustomer(currentCustomer);
    cout << endl;
    cout << "----------------------------------------------------" << endl;
    cout << "[主料] 饼:" << pancake << " 肉:" << meat << endl;
    cout << "[配料] 黄瓜:" << cucumber << " 薯条（卷饼配料）：" << Frenchfries << " 沙司:" << sauce << " 薯条配料:" << Ingredients << " 番茄酱:" << tomatosauce << endl;
    cout << "[耗材] 包装纸:" << paper << " 包装盒:" << box << " 杯子:" << cup << endl;
    cout << "----------------------------------------------------" << endl;
    cout << ">>饼薄馅足料超猛，卷完直接香到懵！<<" << endl;
    cout << "----------------------------------------------------" << endl;
    cout << "指令帮助：" << endl;
    cout << "卷饼制作：【1】放饼 【2】加肉 【3】加黄瓜 【4】加薯条 【5】加沙司 【6】加番茄酱 【7】卷起来 【8】包装 【9】给顾客 " << endl;
    cout << "小吃制作：【q】拿盒 【w】装薯条 【t】薯条配料【e】给顾客 | 【a】拿杯子 【s】接可乐 【d】给顾客" << endl;
    cout << "库存管理：【m】切肉 【z】补肉 ||【i】切薯条 【o】炸薯条 【r】补薯条 ||【c】补包装纸 【u】补饼 【v】补配料 【n】补杯子 " << endl;
    cout << "【j】补盒子" << endl;
    cout << "=======================================================" << endl;
    cout << "请注意：请确保顾客的每一个需求都得到满足,（多加或少加都视为不满足），该顾客才会心满意足地离开！" << endl;
    cout << "请输入指令：" << endl;

}


void playday() {

    totalday++;
    int remaintime = maketime;
    int daygold = 0;
    int day = 1;

    int step1 = 0;;//1 放饼 2 肉 3 黄瓜 4 沙司 5 薯条配料 6 番茄酱 7 卷起 8 包起
    int step2 = 0;//q拿盒子 w装薯条 5放薯条配料 e给顾客
    int step3 = 0;//a拿杯子 s装可乐 d给顾客

    // 调用结构体 当前顾客需求
    Customer currentCustomer = generateCustomer();
    int remainpatience = currentCustomer.patience;

    gotoboom();
    clearScreen();
    mainPage(totalday, remaintime, remainpatience, daygold + gold,
        pancake, meat, cucumber, sauce, tomatosauce, Ingredients, paper,
        box, cup, Frenchfries, colaSyrup, step1, step2, step3, currentCustomer);

    char operation = ' ';
    while (true) {
        if (_kbhit()) {
            gotoboom();

            operation = _getch();//从键盘拿操作

            cout << operation << endl;

            if (operation == 'b' || operation == 'B') {
                gold += daygold;
                gotoboom();
                cout << "今日打烊！" << endl;
                anyKey();
                return;
            }

            switch (operation) {
            case '1':
                gotoboom();
                if (currentCustomer.wantPancake) {
                    if (pancake > 0 && step1 == 0) {
                        pancake--;
                        gotoboom();
                        cout << "已加卷饼！" << endl;
                        anyKey();
                        step1 += 1;
                    }
                    else if (pancake == 0) { gotoboom(); cout << "请补充饼！" << endl; anyKey(); }
                }
                break;

            case '2':
                gotoboom();
                if (!currentCustomer.ordered[1]) {
                    gotoboom();
                    cout << "顾客不要肉！" << endl;
                    anyKey();
                    break;
                }
                else {
                    if (meat > 0) {
                        meat--;
                        gotoboom();
                        cout << "已加肉！" << endl;
                        anyKey();
                        if (meat <= 0) {
                            if (AutomaticMeatSlicer) {
                                meat = 10;
                            }
                            else { gotoboom(); cout << "请补充肉！" << endl; anyKey(); }
                        }
                        step1 = 2;
                    }
                }
                break;

            case'3':
                gotoboom();
                if (!currentCustomer.ordered[2]) {
                    gotoboom();
                    cout << "顾客不要黄瓜！" << endl;
                    anyKey();
                }
                else {
                    if (cucumber > 0) {
                        cucumber--;
                        gotoboom();
                        cout << "已加黄瓜！" << endl;
                        anyKey();
                        step1 = 3;
                    }
                    else if (cucumber <= 0) {
                        gotoboom();
                        cout << "请补充黄瓜！" << endl;
                        anyKey();
                    }
                }
                break;

            case '4':
                gotoboom();
                if (!currentCustomer.ordered[3]) {
                    gotoboom();
                    cout << "顾客不要卷饼中加薯条！" << endl;
                    anyKey();
                }
                else {
                    if (Frenchfries > 0) {
                        Frenchfries--;
                        gotoboom();
                        cout << "已加薯条！" << endl;
                        anyKey();
                        step1 = 4;
                    }
                    else {
                        gotoboom();
                        cout << "请补充薯条！" << endl;
                        anyKey();
                    }
                }
                break;

            case '5':
                gotoboom();
                if (!currentCustomer.ordered[4]) {
                    gotoboom();
                    cout << "顾客不要沙司！" << endl;
                    anyKey();
                }
                else {
                    if (sauce > 0) {
                        sauce--;
                        gotoboom();
                        cout << "已加沙司！" << endl;
                        anyKey();
                        step1 = 5;
                    }
                    else {
                        gotoboom();
                        cout << "请补充沙司！" << endl;
                        anyKey();
                    }
                }
                break;

            case '6':
                gotoboom();
                if (!currentCustomer.ordered[5]) {
                    gotoboom();
                    cout << "顾客不要番茄酱！" << endl;
                    anyKey();
                }
                else {
                    if (tomatosauce > 0) {
                        tomatosauce--;
                        gotoboom();
                        cout << "已加番茄酱！" << endl;
                        anyKey();
                        step1 = 6;
                    }
                    else {
                        gotoboom();
                        cout << "请补充番茄酱！" << endl;
                        anyKey();
                    }
                }
                break;

            case '7':
                gotoboom();
                roll = true;
                gotoboom();
                cout << "已卷起！" << endl;
                anyKey();
                step1 = 7;
                break;

            case'8':
                gotoboom();
                pack = true;
                if (paper <= 0) {
                    cout << "请补充包装纸！" << endl;
                    anyKey();
                }
                else {
                    paper--;
                    gotoboom();
                    cout << "已包起！" << endl;
                    anyKey();
                    step1 = 7;
                }
                break;

            case '9':
                gotoboom(); 
                {
                // 给顾客卷饼：校验点餐/配料/是否已卷/包装
                if (!currentCustomer.wantPancake) {
                    gotoboom();
                    cout << "顾客未点卷饼！" << endl;
                    anyKey();
                    break;
                }
                // 检查配料完整性（顺序由 checkPancake 负责），并且必须已卷与已包装
                if (!checkPancake(currentCustomer, step1)) {
                    gotoboom();
                    cout << "配料不完整或顺序错误！无法交付！" << endl;
                    anyKey();
                    break;
                }
                if (!roll || !pack) {
                    gotoboom();
                    cout << "请确保已卷起并且已包装！" << endl;
                    anyKey();
                    break;
                }

                // 成功交付
                daygold += perPrice;
                step1 = 8;
                roll = false;
                pack = false;
                cout << "卷饼交付成功！金币+" << perPrice << "！" << endl;
                anyKey();
                //gotoboom();
                break;
            }
                    //===============制作薯条=================

            case 'q':
                if (step2 == 0) {
                    if (box > 0) {
                        box--;
                        gotoboom();
                        cout << "已拿盒子！" << endl;
                        anyKey();
                        step2 += 1;
                    }
                    else { gotoboom(); cout << "请补充盒子！" << endl; anyKey(); }
                }
                break;

            case'w':
                if (step2 == 1) {
                    if (paper > 0 && Frenchfries > 0) {
                        paper--;
                        Frenchfries--;
                        gotoboom();
                        cout << "已包装！" << endl;
                        anyKey();
                        step2 += 1;
                    }
                    else {
                        if (paper == 0) {
                            gotoboom();
                            cout << "请补充包装纸" << endl; anyKey();
                        }
                        else if (Frenchfries == 0) {
                            gotoboom();
                            cout << "请补充薯条" << endl; anyKey();
                        }
                    }
                }
                else {
                    gotoboom();
                    cout << "请完成前面的步骤！" << endl; anyKey();
                }
                break;

            case 't':
                if (step2 == 2) {
                    if (Ingredients > 0) {
                        Ingredients--;
                        gotoboom();
                        cout << "已撒薯条配料！" << endl;
                        anyKey();
                        step2 += 1;
                    }
                    else { gotoboom(); cout << "请补充薯条配料！" << endl; anyKey(); }
                }
                else { gotoboom(); cout << "请完成前面的步骤！" << endl; anyKey(); }
                break;

            case 'e': {
                if (step2 == 3) {
                    if (currentCustomer.wantFries) {
                        step2 = 4;
                        daygold += perFries;
                        gotoboom();
                        cout << "薯条已交付！金币+5！" << endl;
                        anyKey();
                    }
                    else {
                        gotoboom();
                        cout << "顾客未点！" << endl;
                        anyKey();
                    }
                }
                else {
                    gotoboom();
                    cout << "请完成前面的步骤！" << endl;
                    anyKey();
                }
                break;
            }
                    //============制作可乐============

            case 'a':
                if (step3 == 0) {
                    if (cup > 0) {
                        cup--;
                        gotoboom();
                        cout << "已拿杯子！" << endl;
                        anyKey();
                        step3 += 1;
                    }
                    else { if (cup == 0) gotoboom(); cout << "请补充杯子！" << endl; anyKey(); }
                }
                break;

            case 's':
                if (step3 == 1) {
                    if (colaSyrup > 0) {
                        colaSyrup--;
                        gotoboom();
                        cout << "已接可乐！" << endl;
                        anyKey();
                        step3 += 1;
                    }
                    else { gotoboom(); cout << "请补充可乐原浆！" << endl; anyKey(); }
                }
                else { gotoboom(); cout << "请完成前面的步骤！" << endl; anyKey(); }
                break;

            case 'd': {
                if (step3 == 2) {
                    if (currentCustomer.wantCola) {
                        daygold += perCola;
                        gotoboom();
                        cout << "可乐已交付！金币+10！" << endl;
                        anyKey();
                        step3 = 3;
                    }
                    else { gotoboom(); cout << "顾客未点！" << endl; anyKey(); }
                }
                else { gotoboom(); cout << "请完成前面的步骤！" << endl; anyKey(); }
                break;
            }
                    //========补货=================


            case 'm': {
                if (!AutomaticMeatSlicer) {
                    gotoboom();
                    cout << "已成功切肉！" << endl;
                    hasCutmeat = true;
                    anyKey();
                }
                else { gotoboom(); cout << "已有自动切肉机！无需手动补肉！" << endl; anyKey(); }
                break;
            }

            case 'z': {
                if (AutomaticMeatSlicer == true) {
                    gotoboom();
                    cout << "已有自动切肉机！无需手动补肉！" << endl;
                    anyKey();
                    break;
                }
                else {
                    int meatneed = 10 - meat;
                    if (daygold < permeat * meatneed) {
                        gotoboom();
                        cout << "金币不足！" << endl;
                        anyKey();
                    }
                    else {
                        if (hasCutmeat == false) {
                            gotoboom();
                            cout << "请先切肉！" << endl;
                            anyKey();
                        }
                        else {
                            daygold = daygold - permeat * meatneed;
                            gotoboom();
                            meat = 10;
                            cout << "已成功补充肉！" << endl;
                            hasCutmeat = false;
                            anyKey();
                        }
                    }
                }
                break;
            }
            case'i':
                hasCutFries = true;
                gotoboom();
                cout << "已成功切薯条！" << endl;
                anyKey();
                break;

            case 'o':
                if (!hasCutFries) {
                    gotoboom();
                    cout << "请先切薯条！" << endl;
                    anyKey();
                }
                else {
                    hasFriedfries = true;
                    gotoboom();
                    cout << "已成功炸薯条！" << endl;
                    anyKey();
                }
                break;

            case 'r': {
                int Frenchfriesneed = 10 - Frenchfries;
                if (daygold < perFrenchfries * Frenchfriesneed) {
                    gotoboom();
                    cout << "金币不足！" << endl;
                    anyKey();
                }
                else {
                    if (hasFriedfries == true && hasCutFries == true) {
                        daygold = daygold - perFrenchfries * Frenchfriesneed;
                        gotoboom();
                        cout << "已成功补充薯条！" << endl;
                        hasFriedfries = false;
                        hasCutFries = false;
                        anyKey();
                    }
                    else {
                        gotoboom();
                        cout << "请先完成前面的准备工作！" << endl;
                        anyKey();
                    }
                }
                Frenchfries = 10;
                break;
            }

            case 'c': {
                int paperneed = 10 - paper;
                if (daygold < perpaper * paperneed) {
                    gotoboom();
                    cout << "金币不足！" << endl;
                    anyKey();
                }
                else {
                    daygold = daygold - perpaper * paperneed;
                    paper = 10;
                    gotoboom();
                    cout << "已成功补充包装纸！" << endl;
                    anyKey();
                }
                break;
            }
            case 'u': {
                int pancakeneed = 10 - pancake;
                if (daygold < perpancake * pancakeneed) {
                    gotoboom();
                    cout << "金币不足！" << endl;
                    anyKey();
                }
                else {
                    daygold = daygold - perpancake * pancakeneed;
                    pancake = 10;
                    gotoboom();
                    cout << "已成功补充饼！" << endl;
                    anyKey();
                }
                break;
            }

            case 'v': {
                int Ingredientsneed = 10 - Ingredients;
                if (daygold < perIngredients * Ingredientsneed) {
                    gotoboom();
                    cout << "金币不足！" << endl;
                    anyKey();
                }
                else {
                    daygold = daygold - perIngredients * Ingredientsneed;
                    Ingredients = 10;
                    gotoboom();
                    cout << "已成功补充薯条配料！" << endl;
                    anyKey();
                }
                break;
            }

            case 'n': {
                int cupneed = 10 - cup;
                if (daygold < percup * cupneed) {
                    gotoboom();
                    cout << "金币不足！" << endl;
                    anyKey();
                }
                else {
                    daygold = daygold - percup * cupneed;
                    cup = 10;
                    gotoboom();
                    cout << "已成功补充杯子！" << endl;
                    anyKey();
                }
                break;
            }

            case 'j': {
                int boxneed = 10 - box;
                if (daygold < perbox * boxneed) {
                    gotoboom();
                    cout << "金币不足！" << endl;
                    anyKey();
                }
                else {
                    daygold = daygold - perbox * boxneed;
                    box = 10;
                    gotoboom();
                    cout << "已成功补充盒子！" << endl;
                    anyKey();
                }
                break;
            }

            default: {
                gotoboom();
                cout << "请根据提示输入！" << endl;
                anyKey();
                break;
            }
            }
            clearScreen();
            mainPage(totalday, remaintime, remainpatience, daygold + gold,
                pancake, meat, cucumber, sauce, tomatosauce, Ingredients, paper,
                box, cup, Frenchfries, colaSyrup, step1, step2, step3, currentCustomer);

        }
        //======================================================
        Sleep(1000);
        remaintime--;
        remainpatience--;
        showTimeLine(totalday, remaintime, remainpatience, daygold + gold);

        bool isAllrequirement = true;

        if (currentCustomer.wantPancake && step1 != 8) {
            isAllrequirement = false;
        }
        if (currentCustomer.wantFries && step2 != 4) {
            isAllrequirement = false;
        }
        if (currentCustomer.wantCola && step3 != 3) {
            isAllrequirement = false;
        }


        if (remainpatience <= 0) {
            // 重置制作状态
            gotoboom();
            cout << "顾客耐心耗尽！已离开！" << endl;
            anyKey();
            step1 = 0;
            step2 = 0;
            step3 = 0;
            roll = false;
            pack = false;
            // 先生成新顾客，再设定耐心
            currentCustomer = generateCustomer();
            remainpatience = currentCustomer.patience;
            gotoboom();
            cout << "新顾客来了！" << endl;
            anyKey();
            clearScreen();
            mainPage(totalday, remaintime, remainpatience, daygold + gold,
                pancake, meat, cucumber, sauce, tomatosauce, Ingredients, paper,
                box, cup, Frenchfries, colaSyrup, step1, step2, step3, currentCustomer);
        }
        else if (isAllrequirement) {
            gotoboom();
            cout << "顾客要求已满足！" << endl;
            cout << "新顾客来了！" << endl;
            anyKey();
            step1 = 0;
            step2 = 0;
            step3 = 0;
            roll = false;
            pack = false;
            // 先生成新顾客，再设定耐心
            currentCustomer = generateCustomer();
            remainpatience = currentCustomer.patience;
            clearScreen();
            mainPage(totalday, remaintime, remainpatience, daygold + gold,
                pancake, meat, cucumber, sauce, tomatosauce, Ingredients, paper,
                box, cup, Frenchfries, colaSyrup, step1, step2, step3, currentCustomer);
        }
        if (remaintime <= 0) {
            gold += daygold;
            return;
        }
    }
}
int main() {
    srand((unsigned int)time(nullptr));
    while (true) {
        showMenu();
        int choice;
        cin >> choice;
        switch (choice) {
        case 1:
            clearScreen();
            gotoboom();
            cout << "---进入营业---" << endl;
            playday();
            break;

        case 2:
            if (!goldPlate && gold >= 100) {
                gold -= 100;
                goldPlate = true;
                perPrice += 5;
                gotoboom();
                cout << "恭喜你获得金盘子！" << endl;
                cout << "每个卷饼获得金盘子魔法！价值+5！" << endl;
            }
            else if (goldPlate) {
                gotoboom();
                cout << "你已购买！无需重复购买！";
                anyKey();
            }
            else {
                gotoboom();
                cout << "你的金币不足！" << endl;
                anyKey();
            }
            break;

        case 3:
            if (!AutomaticMeatSlicer && gold >= 100) {
                gold -= 100;
                AutomaticMeatSlicer = true;
                gotoboom();
                cout << "已购买自动切肉机！肉会自动补满！" << endl;
                anyKey();
            }
            else if (AutomaticMeatSlicer) {
                gotoboom();
                cout << "你已购买！无需重复购买！" << endl;
                anyKey();
            }
            else {
                gotoboom();
                cout << "你的金币不足！" << endl;
                anyKey();
            }
            break;

        case 4: {
            if (gold < 5) {
                cout << "金币不足！要更努力赚金币哦！" << endl;
                anyKey();
            }
            else {
                cout << "成功投喂点点狐点点！点点成长值+5！" << endl;
                gold -= 5;
                diandian += 5;
                if (diandian == 10) {
                    cout << endl << "K!nzmzmq!" << endl;
                }
                else if (diandian == 20) {
                    cout << endl << "(#$*$# ) 点点长大了一点！" << endl;
                }
                else if (diandian == 30) {
                    cout << endl << "(#o# ) 好厉害！" << endl;
                }
                else if (diandian == 50) {
                    cout << endl << "(*.* )点点长胖了一点！" << endl;
                }
                else if (diandian == 60) {
                    cout << endl << "强成啥样了！" << endl;
                }
                else if (diandian == 70) {
                    cout << endl << "点点要开始跑步减肥啦 (/*,*\)" << endl;
                }
                else if (diandian == 80) {
                    cout << endl << "点点已经是一只圆滚滚的狐狸啦！（%*。*%）" << endl;
                }
                else if (diandian == 90) {
                    cout << endl << "点点收到投喂并吧唧亲了你一口" << endl;
                }
                else if (diandian == 100) {
                    cout << endl << "爱你搭档！" << endl;
                    cout << "  * *" << endl;
                    cout << "*******" << endl;
                    cout << " *****" << endl;
                    cout << "  ***" << endl;
                    cout << "   *" << endl;
                }
                anyKey();
            }
            break;
        }

        case 5:
            gotoboom();
            cout << "----退出游戏----" << endl;
            return 0;

        default:
            gotoboom();
            cout << "无效输入！" << endl;
            anyKey();
            break;

        }
    }
    return 0;
}都替换 其他都别动
