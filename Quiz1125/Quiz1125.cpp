#define _CRT_NONSTDC_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#include <cstring>
#include <stdio.h>
#include<stdlib.h>
#include<time.h>
#include<conio.h>
#include<windows.h>
#define QUIZ_MAX 10
#define QUIZ_COUNT 5
#define ENTER 13
#define STR_MAX 100

enum Value
{
    Perfect,
    Great,
    Nice,
    Bad,
    Error,
};

const char* Q[QUIZ_MAX] =
{
    "2020年に発売されヒットしたNintendo Switchのゲーム「〇〇〇〇どうぶつの森」。〇〇〇〇に入る言葉は？",
    "2010年代にスマートフォンでヒットしたソーシャルゲーム「パズドラ」の正式名称は？",
    "2000年代にガラケーでヒットした、自転車に乗った棒人間を操作して遊ぶゲームの名称は？",
    "1990年代にゲームセンターに設置され、ブームとなった写真シール機「プリクラ」の正式名称は？",
    "1980年代に大ヒットした家庭用ゲーム機「ファミコン」の正式名称は？",
    "2025年メジャーリーグのワールドシリーズでMVPを獲得した日本人選手の名前は？",
    "オリックス・バファローズの本拠地の球場の正式名称は？",
    "DHのことを漢字四字でなんと言う？",
    "変化球種「SFF」は「〇〇〇〇〇・フィンガー・ファスト」の略である〇〇〇〇〇に入る言葉は？",
    "北海道日本ハムファイターズが1954年～1972年に使用していた球団名は？",
};

const char* A[QUIZ_MAX] =
{
    "あつまれ",
    "パズル＆ドラゴンズ",
    "チャリ走",
    "プリント倶楽部",
    "ファミリーコンピュータ",
    "山本由伸",
    "京セラドーム大阪",
    "指名打者",
    "スプリット",
    "東映フライヤーズ",
};

const char* MESSAGE[] =
{
    "パーフェクト！",
    "良いですね！",
    "もう少し頑張りましょう",
    "ダメダメ",
};

void Compare(char* answer, int index, int& score);
Value answerValue(int score);
void showMessage(int score, Value value);
void cursor(int y);
void clearScreen();
bool Restart();

int main()
{
    srand((unsigned int)time(NULL));

    char answer[STR_MAX];
    char cpyQ[QUIZ_MAX][STR_MAX];

    char ans;

    Value value;
    int count = 1;
    int score = 0;
    int clearCheck = 0;
    int index = -1;
    int line = 3;
    bool restart;

    time_t start;
    time_t now;
    int limit = 10;

    for (int i = 0; i < QUIZ_MAX; i++)
    {
        strcpy(cpyQ[i], Q[i]);
    }

    while (true)
    {
        int idx = 0;
        answer[0] = '\0';

        start = time(nullptr);
        index = rand() % 10;

        clearCheck = strcmp(Q[index], cpyQ[index]);

        if (clearCheck != 0)
        {
            continue;
        }

        clearScreen();
        printf("%d問目\n%s", count, Q[index]);


        while (true)
        {
            now = time(nullptr);

            cursor(line);
            printf("%s", answer);

            if (kbhit())
            {
                ans = getch();
                if (ans == ENTER)
                {
                    break;
                }
                else
                {
                    answer[idx] = ans;
                    idx++;
                    answer[idx] = '\0';
                }
            }

            if (now - start >= limit)
            {
                printf("時間切れ！");
                break;
            }
            Sleep(50);
        }


        Compare(answer, index, score);

        strcat(cpyQ[index], "CLEAR");
        count++;

        if (count > QUIZ_COUNT)
        {
            value = answerValue(score);
            showMessage(score, value);
            restart = Restart();

            if (restart)
            {
                count = 1;
                continue;
            }
            else
            {
                printf("終了します\n");
                break;
            }
        }

    }

}

void Compare(char* answer, int index, int& score)
{
    int ans = strcmp(answer, A[index]);

    if (ans == 0)
    {
        printf("\n正解！ \n");
        score++;
    }
    else
    {
        printf("\n不正解！正解は %s\n", A[index]);
    }
    Sleep(1000);
}

Value answerValue(int score)
{

    switch (score)
    {
    case 5:
        return Perfect;
    case 4:
    case 3:
        return Great;
    case 2:
    case 1:
        return Nice;
    case 0:
        return Bad;
    }

    return Error;
}

void showMessage(int score, Value value)
{
    if (value == Error)
    {
        printf("エラー\n");
        return;
    }

    printf("あなたは%d問正解しました\n%s\n", score, MESSAGE[value]);
}

void cursor(int y)
{
    printf("\x1b[%dH", y);
}

void clearScreen()
{
    printf("\x1b[2J\x1b[H");
}

bool Restart()
{
    char input = 0;

    printf("もう一度プレイしますか？\nYes：y  No：n");

    do
    {
        (void)scanf("%c", &input);

    } while (input != 'y' && input != 'n');

    if (input == 'y')
    {
        return true;
    }
    else
    {
        return false;
    }

}





