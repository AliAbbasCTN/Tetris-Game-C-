#include <iostream>
#include <windows.h>
#include <ctime>
#include <conio.h>
#include <fstream>
using namespace std;

void gotoRowCol(int rpos, int cpos)
 {
    COORD scrn;
    scrn.X = cpos;
    scrn.Y = rpos;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), scrn);
}

void sleep(int m)
{
    for (int j = 0; j < m * 21000; j++) {}
}

void clearTetromino(char tetromino[4][4])
 {
    for (int i = 0; i < 4; i++)

        for (int j = 0; j < 4; j++)

            tetromino[i][j] = ' ';
}

void outebox(char a, char board[20][20])
{
    for (int i = 0; i < 20; i++)
        {
        board[i][0] = a;

        board[i][19] = a;

        board[19][i] = a;
    }

    for (int i = 0; i < 20; i++)

    {

        for (int j = 0; j < 20; j++)
         {
            gotoRowCol(i, j);

            cout << board[i][j];

        }
    }

}
void saveGame(char board[20][20])
 {

    ofstream file("game_save.txt");
    if (file.is_open()) {
        for (int i = 0; i < 20; i++)
            {

            for (int j = 0; j < 20; j++)
             {

                file << board[i][j];
            }

            file << endl;
        }

        file.close();
        cout <<"Game saved"<< endl;
    }
     else
        {

        cout <<"Error saving game"<< endl;
    }
}

void loadGame(char board[20][20])
 {

    ifstream file("game_save.txt");

    if (file.is_open())

        {

        for (int i = 0; i < 20; i++)
         {

            for (int j = 0; j < 20; j++)

             {

                file >> board[i][j];
            }
        }

        file.close();

        cout <<"Game loaded"<< endl;
    }
     else
        {

        cout <<"Error loading game"<< endl;
    }
}

void rotateTetromino(char tetromino[4][4])
 {

    char temp[4][4];

    for (int i = 0; i < 4; i++)

        for (int j = 0; j < 4; j++)

            temp[j][3 - i] = tetromino[i][j];

    for (int i = 0; i < 4; i++)

        for (int j = 0; j < 4; j++)

            tetromino[i][j] = temp[i][j];
}

void ITetromino(char symbol, char tetromino[4][4])
 {
    clearTetromino(tetromino);

    for (int i = 0; i < 4; i++)

        tetromino[i][1] = symbol;
}

void TTetromino(char symbol, char tetromino[4][4])
{
    clearTetromino(tetromino);

    tetromino[1][1] = symbol;

    tetromino[1][0] = symbol;

    tetromino[1][2] = symbol;

    tetromino[2][1] = symbol;
}

void LTetromino(char symbol, char tetromino[4][4])
{
    clearTetromino(tetromino);

    tetromino[0][1]=symbol;

    tetromino[1][1]=symbol;

    tetromino[2][1]=symbol;

    tetromino[2][2]=symbol;
}

void ZTetromino(char symbol, char tetromino[4][4])
{
    clearTetromino(tetromino);

    tetromino[1][0]=symbol;

    tetromino[1][1]=symbol;

    tetromino[2][1]=symbol;

    tetromino[2][2]=symbol;
}

void SquareTetromino(char symbol, char tetromino[4][4])
 {
    clearTetromino(tetromino);

    tetromino[1][1]=symbol;

    tetromino[1][2]=symbol;

    tetromino[2][1]= symbol;

    tetromino[2][2]=symbol;
}

bool canPlace(char board[20][20], char tetromino[4][4], int row, int col)

 {

    for (int i=0;i<4;i++)

        {

        for (int j=0;j<4;j++)
        {
            if (tetromino[i][j]!= ' ')
            {
                int newRow=row +i;

                int newCol=col+j;

                if (newRow >20||newCol<0||newCol>20||board[newRow][newCol] != ' ')

                    return false;

            }
        }
    }

    return true;
}

void placeTetromino(char board[20][20],char tetromino[4][4],int row,int col)

 {

    for (int i=0;i<4;i++)
        {
        for (int j=0;j<4;j++)
        {
            if (tetromino[i][j] != ' ')

                board[row + i][col + j] = tetromino[i][j];
        }
    }
}

int clearFullRows(char board[20][20])
 {
    int clearedRows = 0;

    for (int i = 19; i >= 0; i--) {
        bool fullRow = true;
        for (int j = 0; j < 20; j++) {
            if (board[i][j] == ' ') {
                fullRow = false;
                break;
            }
        }
        if (fullRow) {
            clearedRows++;
            for (int k = i; k > 0; k--) {
                for (int j = 0; j < 20; j++) {
                    board[k][j] = board[k - 1][j];
                }
            }
            for (int j = 0; j < 20; j++) {
                board[0][j] = ' ';
            }
            i++;
        }
    }
    return clearedRows;
}
void displayBoard(char board[20][20])
 {
    for (int i=0;i<20;i++)
        {
        for (int j=0;j<20; j++)
         {
            gotoRowCol(i, j);

            cout << board[i][j];
        }
    }
}

void displayTetromino(char tetromino[4][4], int row, int col)
 {
     int score;

    for (int i = 0; i < 4; i++)

        {

        for (int j = 0; j < 4; j++)

        {

            if (tetromino[i][j] != ' ')
             {
                gotoRowCol(row + i, col + j);


                cout  <<"\a"<<tetromino[i][j];

                gotoRowCol(2,30);

                cout<<"score"<<score;

            }

        }
    }
}

void clearTetrominoDisplay(char tetromino[4][4], int row, int col)
{
    for (int i=0;i<4;i++)

        {

        for (int j=0;j<4;j++)

        {

            if (tetromino[i][j] != ' ')

            {

                gotoRowCol(row + i, col + j);


                cout << ' ';
            }
        }
    }
}

void controlTetromino(int &col, bool &rotate, char board[20][20])
{
    if (kbhit())

        {

        char key=getch();


        if (key==-32)

            {

            key=getch();

            if (key==75)

                col=col-1;

            else if

                (key==77)

                col=col+1;

        }
         else

            if (key=='R'||key== 'r')

         {
            rotate = true;

        }
         else
            if (key== 's'||key== 'S')
         {

            saveGame(board);

        }
         else
            if (key == 'l' || key == 'L')
             {

            loadGame(board);
        }
    }
}

 void Desijogard()

 {
     int row1=20;

        int col1=0;

        char a=219;

    for(int i=0;i<20;i++)

    {

    gotoRowCol(row1,col1);

    cout<<a;

    col1=col1+1;

    }
 }

bool gameLoop(char board[20][20], int &score)
 {;
    char tetromino[4][4];

    int row = 0, col = 7;

    bool rotate = false;

    int type = rand() % 5;

    switch (type)
     {
        case 0:
             ITetromino(219, tetromino);
              break;
        case 1:
            TTetromino(219, tetromino);
             break;
        case 2:
             LTetromino(219, tetromino);
              break;
        case 3:
            ZTetromino(219, tetromino);
             break;
        case 4:
            SquareTetromino(219, tetromino);
            break;
    }

    while (true)

        {

        clearTetrominoDisplay(tetromino, row, col);

        controlTetromino(col, rotate, board);

        if (rotate)
            {

            rotateTetromino(tetromino);

            if (!canPlace(board, tetromino, row, col))
                rotateTetromino(tetromino);
            rotate = false;
        }

        if (canPlace(board, tetromino, row + 1, col))
            {

            row = row + 1;

        }
         else
            {

            placeTetromino(board, tetromino, row, col);

            score =score+clearFullRows(board);

            displayBoard(board);

            return true;
        }

        displayTetromino(tetromino, row, col);

        Desijogard();


        sleep(9000);
    }
}




 int main()
  {
    char board[20][20];
    int score = 0;
    int s;



    gotoRowCol(13,70);

    cout<<"Welcome to Tetris Game ";

    gotoRowCol(15,70);

    cout<<"Hope You will Enjoy";

    gotoRowCol(17,70);

    cout<<"Game details are:";

    gotoRowCol(19,70);

    cout<<"Use Arrow for left and Right movement";

    gotoRowCol(21,70);

    cout<<"For rotating any Tetromino use R or r";

    gotoRowCol(23,70);

    cout<<"For saving game use S or s";


    gotoRowCol(27,70);

    cout<<"Beginner:";

    gotoRowCol(29,70);

    cout<<"Ali Abbas";


    gotoRowCol(25,70);

    cout<<"For loading game use l or L";

    cin>>s;

    system("CLS");
    gotoRowCol(2,30);
    cout<<"Score:";


    for (int i = 0; i < 20; i++)

        for (int j = 0; j < 20; j++)

            board[i][j] = ' ';

    outebox(219, board);

{



    while (gameLoop(board, score))
        {

    }


    cout << "Game Over";


    return 0;
}
  }
