#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <vector>
#include <string>
#include <iostream>
using namespace std;

class Board {
public:
    string writer;
    string content;
    string day;
};

void inputBoard(vector<Board>& see) {
    Board b;

    printf("작성자 이름 >>");
    getline(cin, b.writer);

    printf("내용 입력 >>");
    getline(cin, b.content);

    printf("날짜 입력 >>");
    getline(cin, b.day);

    see.push_back(b);
}

void printBoard(vector<Board>& see) {
    printf("******** 게시판입니다.(%d개) ********\n", see.size());

    for (int i = 0; i < see.size(); i++) {
        cout << i + 1 << ": " << see[i].content << endl;
    }

    printf("*******************************\n");
}

void searchBoard(vector<Board>& see) {

    int menu;
    int found = 0;
    string key;

    printf("1.작성자 검색 2.날짜 검색 3.단어 검색>>");
    scanf("%d", &menu);
    cin.ignore();

    printf("검색어 입력>>");
    getline(cin, key);

    for (int i = 0; i < see.size(); i++) {

        if (menu == 1) {

            if (see[i].writer == key) {
                cout << see[i].content << endl;
                found = 1;
            }
        }

        else if (menu == 2) {

            if (see[i].day == key) {
                cout << see[i].content << endl;
                found = 1;
            }
        }

        else if (menu == 3) {

            if (see[i].content.find(key) != string::npos) {

                cout << "작성자 : " << see[i].writer << endl;
                cout << "날짜 : " << see[i].day << endl;
                cout << "내용 : " << see[i].content << endl;
                cout << endl;

                found = 1;
            }
        }
    }

    if (found == 0) {
        printf("검색 결과가 없습니다.\n");
    }
}

void deletecontent(vector<Board>& see) {

    string name;
    int select;
    int num;
    int found = 0;

    printf("삭제할 게시글 작성자 입력(1) 번호(2)>>");
    scanf("%d", &select);
    cin.ignore();

    if (select == 1) {

        printf("작성자 입력>>");
        getline(cin, name);

        for (int i = 0; i < see.size(); i++) {

            if (name == see[i].writer) {

                see.erase(see.begin() + i);
                found = 1;
                break;
            }
        }
    }

    else if (select == 2) {

        for (int i = 0; i < see.size(); i++) {
            cout << i + 1 << ":" << see[i].content << endl;
        }

        printf("삭제할 게시판 번호를 고르세요>>");
        scanf("%d", &num);
        cin.ignore();

        if (num >= 1 && num <= see.size()) {

            see.erase(see.begin() + (num - 1));
            found = 1;
        }
    }

    if (found == 0)
        printf("해당 작성자의 게시글이 없습니다.\n");

    cout << "****현재 게시글****" << endl;

    for (int i = 0; i < see.size(); i++) {
        cout << i + 1 << ":" << see[i].content << endl;
    }
}

void newContent(vector<Board>& see) {

    string name;
    int found = 0;
    int menu;

    printf("수정할 게시글 작성자를 입력하세요>>");
    getline(cin, name);

    for (int i = 0; i < see.size(); i++) {

        if (name == see[i].writer) {

            printf("1.작성자 수정 2.내용 수정 3.날짜 수정>>");
            scanf("%d", &menu);
            cin.ignore();

            if (menu == 1) {

                printf("새 작성자 입력>>");
                getline(cin, see[i].writer);
            }

            else if (menu == 2) {

                printf("새 내용 입력>>");
                getline(cin, see[i].content);
            }

            else if (menu == 3) {

                printf("새 날짜 입력>>");
                getline(cin, see[i].day);
            }

            found = 1;
            break;
        }
    }

    if (found == 0) {
        printf("해당 작성자의 글이 없습니다.\n");
    }

    printBoard(see);
}

void saveFile(vector<Board>& see) {

    FILE* fp = fopen("board.txt", "w");

    if (fp == NULL) {
        printf("파일 열기 실패\n");
        return;
    }

    for (int i = 0; i < see.size(); i++) {

        fprintf(fp, "%s\n", see[i].writer.c_str());
        fprintf(fp, "%s\n", see[i].day.c_str());
        fprintf(fp, "%s\n", see[i].content.c_str());
    }

    fclose(fp);

    printf("파일 저장 완료\n");
}

void loadFile(vector<Board>& see) {

    FILE* fp = fopen("board.txt", "r");

    if (fp == NULL) {
        printf("저장된 파일이 없습니다.\n");
        return;
    }

    see.clear();

    char writer[100];
    char day[100];
    char content[100];

    while (fgets(writer, sizeof(writer), fp) != NULL) {

        fgets(day, sizeof(day), fp);
        fgets(content, sizeof(content), fp);

        Board b;

        b.writer = writer;
        b.day = day;
        b.content = content;

        if (b.writer[b.writer.size() - 1] == '\n')
            b.writer.erase(b.writer.size() - 1);

        if (b.day[b.day.size() - 1] == '\n')
            b.day.erase(b.day.size() - 1);

        if (b.content[b.content.size() - 1] == '\n')
            b.content.erase(b.content.size() - 1);

        see.push_back(b);
    }

    fclose(fp);

    printf("파일을 불러왔습니다.\n");
}

int main() {

    vector<Board> see;
    int select;

    loadFile(see);

    while (1) {

        printf("1:게시글 입력, 2:게시글 보기, 3:게시글 검색>> 4.게시글 삭제>> 5.게시글 수정>> 6.파일에 저장>> 7.종료>> ");

        scanf("%d", &select);
        cin.ignore();

        switch (select) {

        case 1:
            inputBoard(see);
            break;

        case 2:
            printBoard(see);
            break;

        case 3:
            searchBoard(see);
            break;

        case 4:
            deletecontent(see);
            break;

        case 5:
            newContent(see);
            break;

        case 6:
            saveFile(see);
            break;

        case 7:
            return 0;

        default:
            printf("다시 선택해주세요\n");
            break;
        }
    }
}
