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

void searchWriter(vector<Board>& see) {
    string name;
    int found = 0;
    printf("작성자 이름을 입력하세요: ");
    getline(cin, name);

    for (int i = 0; i < see.size(); i++) {
        if (name == see[i].writer) {
            cout << see[i].content << endl;
            found = 1;
        }
    }
    if (found == 0) {
        printf("작성한 글이 없습니다.\n");
    }
}

void searchDay(vector<Board>& see) {
    int found = 0;
    string dayday;
    printf("작성 날짜 입력>>");
    getline(cin, dayday);

    for (int i = 0; i < see.size(); i++) {
        if (dayday == see[i].day) {
            cout << see[i].content << endl;
            found = 1;
        }
    }
    if (found == 0) {
        printf("작성한 글이 없습니다.\n");
    }
}

void searchWord(vector<Board>& see) {
    string word;
    int select;
    int found = 0;

    printf("검색할 단어 입력 >> ");
    getline(cin, word);

    for (int i = 0; i < see.size(); i++) {
        // see[i].content.find(word) >= 0
        if (see[i].content.find(word) != string::npos) {
            cout << "작성자 : " << see[i].writer << endl;
            cout << "날짜 : " << see[i].day << endl;
            cout << "내용 : " << see[i].content << endl;
            cout << endl;
            found = 1;
        }
    }
    if (found == 0)
        printf("해당 단어가 포함된 게시글이 없습니다.\n");
}

void deletecontent(vector<Board>&see) {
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

    cout << "****현재 게시글**** " << endl;

    for(int i = 0; i < see.size(); i++) {
        cout << i + 1 << ":" << see[i].content << endl;
        }
}

void newContent(vector<Board>& see) {
    string name;
    int found = 0;
   
    printf("수정할 게시글 작성자를 입력하세요>>");
    getline(cin, name);
    for (int i = 0; i < see.size(); i++) {
        if (name == see[i].writer) {
            printf("새 내용을 입력하세요>>");
            getline(cin, see[i].content);
            found = 1;
            break;
        }
    }
    if (found == 0) {
        printf("해당 작성자의 글이 없습니다.\n");
    }
    printBoard(see);
}

int main() {
    vector<Board> see;
    int select;

    while (1) {
        printf("1:게시글 입력, 2:게시글 보기, 3:작성자 검색>> 4.날짜 검색>> 5.단어로 검색>> 6.게시글 삭제>> 7.게시글 수정>> 8.종료>> ");
        scanf("%d", &select);
        cin.ignore();
        //getchar();

        if (select == 1) {
            inputBoard(see);
        }
        else if (select == 2) {
            printBoard(see);
        }
        else if (select == 3) {
            searchWriter(see);
        }
        else if (select == 4) {
            searchDay(see);
        }

        else if (select == 5) {
            searchWord(see);

        }
        else if (select == 6) {
            deletecontent(see);
        }
        else if (select == 7) {
            newContent(see);
        }
        else if (select == 8) {
            break;
        }
        else  {
            printf("다시 선택해주세요\n");
        }
   
    }
}
