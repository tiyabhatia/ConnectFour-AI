#include <windows.h>
#include <string>
#include <algorithm>
using namespace std;

const int ROWS = 6, COLS = 7, CELL = 80, RADIUS = 30;
int board[ROWS][COLS] = {0};
bool playerTurn = true, gameOver = false;
string message = "Your turn! (Red)";
HWND hwnd;

bool checkWin(int p) {
    for(int r=0;r<ROWS;r++) for(int c=0;c<COLS-3;c++) if(board[r][c]==p&&board[r][c+1]==p&&board[r][c+2]==p&&board[r][c+3]==p) return true;
    for(int r=0;r<ROWS-3;r++) for(int c=0;c<COLS;c++) if(board[r][c]==p&&board[r+1][c]==p&&board[r+2][c]==p&&board[r+3][c]==p) return true;
    for(int r=0;r<ROWS-3;r++) for(int c=0;c<COLS-3;c++) if(board[r][c]==p&&board[r+1][c+1]==p&&board[r+2][c+2]==p&&board[r+3][c+3]==p) return true;
    for(int r=0;r<ROWS-3;r++) for(int c=3;c<COLS;c++) if(board[r][c]==p&&board[r+1][c-1]==p&&board[r+2][c-2]==p&&board[r+3][c-3]==p) return true;
    return false;
}

bool isFull() { for(int c=0;c<COLS;c++) if(board[0][c]==0) return false; return true; }

int getRow(int col) { for(int r=ROWS-1;r>=0;r--) if(board[r][col]==0) return r; return -1; }

int scoreWindow(int w[], int p) {
    int op=p==2?1:2, pc=0,ec=0,oc=0;
    for(int i=0;i<4;i++){if(w[i]==p)pc++;else if(w[i]==0)ec++;else oc++;}
    if(pc==4)return 100; if(pc==3&&ec==1)return 5; if(pc==2&&ec==2)return 2; if(oc==3&&ec==1)return -4;
    return 0;
}

int scoreBoard(int p) {
    int score=0;
    for(int r=0;r<ROWS;r++) if(board[r][COLS/2]==p) score+=3;
    for(int r=0;r<ROWS;r++) for(int c=0;c<COLS-3;c++){int w[4]={board[r][c],board[r][c+1],board[r][c+2],board[r][c+3]};score+=scoreWindow(w,p);}
    for(int r=0;r<ROWS-3;r++) for(int c=0;c<COLS;c++){int w[4]={board[r][c],board[r+1][c],board[r+2][c],board[r+3][c]};score+=scoreWindow(w,p);}
    for(int r=0;r<ROWS-3;r++) for(int c=0;c<COLS-3;c++){int w[4]={board[r][c],board[r+1][c+1],board[r+2][c+2],board[r+3][c+3]};score+=scoreWindow(w,p);}
    for(int r=0;r<ROWS-3;r++) for(int c=3;c<COLS;c++){int w[4]={board[r][c],board[r+1][c-1],board[r+2][c-2],board[r+3][c-3]};score+=scoreWindow(w,p);}
    return score;
}

int minimax(int depth, int alpha, int beta, bool maxing) {
    if(checkWin(2))return 100000; if(checkWin(1))return -100000;
    if(isFull()||depth==0)return scoreBoard(2)-scoreBoard(1);
    if(maxing){int best=-1000000;for(int c=0;c<COLS;c++){int r=getRow(c);if(r==-1)continue;board[r][c]=2;best=max(best,minimax(depth-1,alpha,beta,false));board[r][c]=0;alpha=max(alpha,best);if(beta<=alpha)break;}return best;}
    else{int best=1000000;for(int c=0;c<COLS;c++){int r=getRow(c);if(r==-1)continue;board[r][c]=1;best=min(best,minimax(depth-1,alpha,beta,true));board[r][c]=0;beta=min(beta,best);if(beta<=alpha)break;}return best;}
}

int getBestMove() {
    int bestScore=-1000000,bestCol=0;
    for(int c=0;c<COLS;c++){int r=getRow(c);if(r==-1)continue;board[r][c]=2;int score=minimax(5,-1000000,1000000,false);board[r][c]=0;if(score>bestScore){bestScore=score;bestCol=c;}}
    return bestCol;
}

void drawBoard(HDC hdc) {
    RECT statusRect = {0, 0, COLS*CELL, CELL};
    HBRUSH darkBrush = CreateSolidBrush(RGB(20,20,20));
    FillRect(hdc, &statusRect, darkBrush);
    DeleteObject(darkBrush);

    SetTextColor(hdc, RGB(255,255,255));
    SetBkMode(hdc, TRANSPARENT);
    RECT textRect = {10, 25, COLS*CELL-10, CELL};
    DrawTextA(hdc, message.c_str(), -1, &textRect, DT_LEFT|DT_VCENTER);

    for(int r=0;r<ROWS;r++) {
        for(int c=0;c<COLS;c++) {
            int x = c*CELL, y = (r+1)*CELL;
            RECT cellRect = {x, y, x+CELL, y+CELL};
            HBRUSH blueBrush = CreateSolidBrush(RGB(30,100,200));
            FillRect(hdc, &cellRect, blueBrush);
            DeleteObject(blueBrush);

            COLORREF color;
            if(board[r][c]==0) color=RGB(20,20,20);
            else if(board[r][c]==1) color=RGB(220,50,50);
            else color=RGB(240,200,0);

            HBRUSH circleBrush = CreateSolidBrush(color);
            HPEN pen = CreatePen(PS_SOLID, 1, color);
            SelectObject(hdc, circleBrush);
            SelectObject(hdc, pen);
            Ellipse(hdc, x+CELL/2-RADIUS, y+CELL/2-RADIUS, x+CELL/2+RADIUS, y+CELL/2+RADIUS);
            DeleteObject(circleBrush);
            DeleteObject(pen);
        }
    }
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch(msg) {
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            drawBoard(hdc);
            EndPaint(hwnd, &ps);
            break;
        }
        case WM_LBUTTONDOWN: {
            if(gameOver || !playerTurn) break;
            int x = LOWORD(lp);
            int col = x / CELL;
            if(col < 0 || col >= COLS) break;
            int row = getRow(col);
            if(row == -1) break;
            board[row][col] = 1;
            if(checkWin(1)){message="You win! Congrats! (Right click to restart)";gameOver=true;}
            else if(isFull()){message="It's a draw! (Right click to restart)";gameOver=true;}
            else{playerTurn=false;message="AI is thinking...";}
            InvalidateRect(hwnd, NULL, TRUE);
            if(!gameOver && !playerTurn) {
                int aiCol = getBestMove();
                int aiRow = getRow(aiCol);
                if(aiRow!=-1) board[aiRow][aiCol]=2;
                if(checkWin(2)){message="AI wins! Try again! (Right click to restart)";gameOver=true;}
                else if(isFull()){message="It's a draw! (Right click to restart)";gameOver=true;}
                else{playerTurn=true;message="Your turn! (Red)";}
                InvalidateRect(hwnd, NULL, TRUE);
            }
            break;
        }
        case WM_RBUTTONDOWN: {
            for(int r=0;r<ROWS;r++) for(int c=0;c<COLS;c++) board[r][c]=0;
            playerTurn=true;
            gameOver=false;
            message="Your turn! (Red)";
            InvalidateRect(hwnd, NULL, TRUE);
            break;
        }
        case WM_DESTROY:
            PostQuitMessage(0);
            break;
    }
    return DefWindowProc(hwnd, msg, wp, lp);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int nCmdShow) {
    WNDCLASS wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = "ConnectFour";
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW+1);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    RegisterClass(&wc);

    hwnd = CreateWindow("ConnectFour", "Connect Four - AI vs You",
        WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT,
        COLS*CELL+16, (ROWS+1)*CELL+39,
        NULL, NULL, hInstance, NULL);

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg;
    while(GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}