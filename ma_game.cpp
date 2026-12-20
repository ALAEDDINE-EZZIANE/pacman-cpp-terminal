#include <iostream>
#include <windows.h>
#include <cstdlib>
#include <ctime>
using namespace std;
void clearScreen() {
    HANDLE hOut;
    COORD Position;
    hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    Position.X = 0;
    Position.Y = 0;
    SetConsoleCursorPosition(hOut, Position);
}
void tabl(int table[17][17] , int p[3] , int b1[2] , int b2[2] , int b3[2] , int b[2] ){
    clearScreen();
    for (int i = 0; i < 17; i++){
        for (int e = 0; e <17; e++){
            if(table[i][e] == 0){
                cout<<"\033[40m" << "  " << "\033[0m";
            }else if(i==p[0] && e==p[1] ){
                cout <<"\033[43m" << "  " << "\033[0m";
            }else if(i==b1[0] && e==b1[1] || i==b2[0] && e==b2[1] || i==b3[0] && e==b3[1] || i==b[0] && e==b[1]){
                cout <<"\033[41m" << "\033[35m  \033[0m" << "\033[0m";
            }else if(table[i][e] == 1){
                cout << "\033[46m" << "' " << "\033[0m";
            }else if(table[i][e] == 2){
                cout << "\033[46m" << "  " << "\033[0m";
            }
        }
        cout << endl;   
    }   
}
void mov(int t[17][17] , int p[3] , int d[2]){
    if(d[0]==-1 && t[p[0]-1][p[1]] != 0){
        t[p[0]][p[1]]=2;
        p[0]--;
        if(t[p[0]-1][p[1]] == 1){
            p[2]++;
        }
    }else if(d[0]==1 && t[p[0]+1][p[1]] != 0){
        t[p[0]+1][p[1]]=2;
        p[0]++;
        if(t[p[0]+1][p[1]] == 1){
            p[2]++;
        }
    }
    if(d[1]==-1 && t[p[0]][p[1]-1] != 0){
        t[p[0]][p[1]]=2;
        p[1]--;
        if(t[p[0]][p[1]-1] == 1){
            p[2]++;
        }
    }else if(d[1]==1 && t[p[0]][p[1]+1] != 0){
        t[p[0]][p[1]]=2;
        p[1]++;
        if(t[p[0]][p[1]+1] == 1){
            p[2]++;
        }
    }
}
void mov_boot(int t[17][17], int p[3], int boot[2], int bootdir[2], int &gg)
{ 
    int faX = 0, faY = 0;
    int itiX = 0, itiY = 0;
   if (gg == 2){
    if (p[0] > boot[0]) itiX = 1;
    else if (p[0] < boot[0]) itiX = -1;

    if (p[1] > boot[1]) itiY = 1;
    else if (p[1] < boot[1]) itiY = -1;
    for (int i = min(p[0], boot[0]); i <= max(p[0], boot[0]); i++)
        if (t[i][boot[1]] == 0) faX++;

    for (int j = min(p[1], boot[1]); j <= max(p[1], boot[1]); j++)
        if (t[boot[0]][j] == 0) faY++;

    if (faX == 0 || faY == 0)
        gg = 2;

    if (gg == 2)
    {
        bootdir[0] = itiX;
        bootdir[1] = itiY;
    }
    else
    {
        if (rand() % 2 == 0)
            bootdir[0] *= -1;
        else
            bootdir[1] *= -1;
    }

    if (t[boot[0] + bootdir[0]][boot[1]] != 0)
        boot[0] += bootdir[0];
    if (t[boot[0]][boot[1] + bootdir[1]] != 0)
        boot[1] += bootdir[1];
   } 
}

/*void mov_boot(int t[17][17],int p[3] , int boot[2] , int bootdir[2] ,int gg){
    int g0=0 , pe0=0 , fa0 = 0 , iti0 = 0;
    int g1=0 , pe1=0 , fa1 = 0 , iti1 = 0;
    if(boot[1]>p[1]){
        g0 = boot[1];
        pe0 = p[1];
        iti0 = -1;
    }else if(boot[1]<p[1]){
        g0 = p[1];
        pe0 = boot[1];
        iti0 = 1;
    }
    if(boot[0]>p[0]){
        g1 = boot[0];
        pe1 = p[0];
        iti1 = -1;
    }else if(boot[0]<p[0]){
        g1 = p[0];
        pe1 = boot[0];
        iti1 = 1;
    }
    for (int e = pe0; e <g0; e++){
        if(t[p[0]][e] == 0){
            fa0++;
        }
    }
    for (int i = pe1; i <g1; i++){
        if(t[i][p[1]] == 0){
            fa1++;
        }
    }
    if((boot[0] == p[0] &&  fa0 == 0) || (boot[1] == p[1] && fa1 == 0)){
        gg=2;
    }
  if(gg == 2){
    srand(time(0));
    int ra = rand() %2;
    if(boot[0] == p[0] &&  fa0 == 0){
            bootdir[0]= iti0;
    }else if(boot[1] == p[1] &&  fa1 == 0){
        bootdir[1]= iti1;
    }else {
        if (ra==0){
            if(bootdir[0]==-1 && t[boot[0]-1][boot[1]] == 0){
                bootdir[0]=1;
            }else if(bootdir[0]==1 && t[boot[0]+1][boot[1]] == 0){
                bootdir[0]=-1;
            }
        }
        if(ra==1){
            if(bootdir[1]==-1 && t[boot[0]][boot[1]-1] == 0){
                bootdir[1]=1;
            }else if(bootdir[1]==1 && t[boot[0]][boot[1]+1] == 0){
                bootdir[1]=-1;
            }
        }
    }
        if(bootdir[0]==-1 && t[boot[0]-1][boot[1]] != 0){
            boot[0]--;
        }else if(bootdir[0]==1 && t[boot[0]+1][boot[1]] != 0){
            boot[0]++;
        }
        if(bootdir[1]==-1 && t[boot[0]][boot[1]-1] != 0){
            boot[1]--;
        }else if(bootdir[1]==1 && t[boot[0]][boot[1]+1] != 0){
            boot[1]++;
        }
    
  }
}*/
int CheckGame(int table[17][17]){
    int nn = 0;
    for (int i = 0; i < 17; i++){
        for (int e = 0; e <17; e++){
            if(table[i][e] == 1){
                nn++;
            }
        }
    }
    if(nn == 0){
        return 1;
    }else{
        return 0;
    }
}
void game_over(int p[3] , int b1[2] , int b2[2] , int b3[2] , int b[2] , bool game){
    bool over1 = (p[0]==b1[0]&&p[1]==b1[1])||(b1[0]==p[0]&&b1[1]==p[1]);
    bool over2 = (p[0]==b2[0]&&p[1]==b2[1])||(b2[0]==p[0]&&b2[1]==p[1]);
    bool over3 = (p[0]==b3[0]&&p[1]==b3[1])||(b3[0]==p[0]&&b3[1]==p[1]);
    bool over4 = (p[0]==b[0]&&p[1]==b[1])||(b[0]==p[0]&&b[1]==p[1]);
    if(p[0]==b1[0]&&p[1]==b1[1] || p[0]==b2[0]&&p[1]==b2[1] || p[0]==b3[0]&&p[1]==b3[1] || p[0]==b[0]&&p[1]==b[1]){
        game = true;
    }else{
        game = false;
    }
}
void hard(int t[17][17] , int p[3] , int boot[2] , int bootdir[2]){
    int g0=0 , pe0=0 , fa0 = 0 , iti0 = 0;
    if(boot[1]>p[1]){
        g0 = boot[1];
        pe0 = p[1];
        iti0 = -1;
    }else if(boot[1]<p[1]){
        g0 = p[1];
        pe0 = boot[1];
        iti0 = 1;
    }
    for (int e = pe0; e <g0; e++){if(t[p[0]][e] == 0){fa0++;}}
    if(boot[0] == p[0] &&  fa0 == 0){
        if(iti0 == 1){bootdir[1]= 1;}
        if(iti0 == -1){bootdir[1]= -1;}
    }
    int g1=0 , pe1=0 , fa1 = 0 , iti1 = 0;
    if(boot[0]>p[0]){
        g1 = boot[0];
        pe1 = p[0];
        iti1 = -1;
    }else if(boot[0]<p[0]){
        g1 = p[0];
        pe1 = boot[0];
        iti1 = 1;
    }
    for (int i = pe1; i <g1; i++){if(t[i][p[1]] == 0){fa1++;}}
    if(boot[1] == p[1] &&  fa0 == 0){
        if(iti0 == 1){bootdir[1]= 1;}
        if(iti0 == -1){bootdir[1]= -1;}
    }
}
int main(){
    int x = -1;
    int bout1[2]={1,1} ,bout1dir[2]={1,1} ;
    int bout2[2]={3,8} ,bout2dir[2]={-1,-1};
    int bout3[2]={1,15},bout3dir[2]={1,-1};
    int bigboss[2]={7,8},bigbossdir[2]={1,1};
    int player[3]={11,7,3};
    int playerdir[2]={-1,1};
    int board[17][17] = {
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
        {0,1,1,1,1,1,1,1,0,1,1,1,1,1,1,1,0},
        {0,1,0,0,1,0,0,1,0,1,0,0,1,0,0,1,0},
        {0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0},
        {0,1,0,0,1,0,1,0,0,0,1,0,1,0,0,1,0},
        {0,1,1,1,1,0,1,1,0,1,1,0,1,1,1,1,0},
        {0,1,0,0,1,0,0,1,0,1,0,0,1,0,0,0,0},
        {0,1,0,0,1,0,1,1,1,1,1,0,1,0,0,0,0},
        {0,1,1,1,1,1,1,0,0,0,1,1,1,1,1,1,0},
        {0,1,0,0,0,0,1,1,0,1,1,1,0,0,0,1,0},
        {0,1,0,0,0,0,0,1,1,1,0,1,0,0,0,1,0},
        {0,1,1,1,1,1,1,1,0,1,1,1,1,1,1,1,0},
        {0,1,0,0,1,0,0,1,0,1,0,0,1,0,0,1,0},
        {0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0},
        {0,1,0,0,1,0,1,0,0,0,1,0,1,0,0,1,0},
        {0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0},
        {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    };
    bool game = false;
    int k = 0;
    while(!game){
        int l = 0 ;
        if (k==3){
            k = 0;
        }
        mov_boot(board ,player, bout1 , bout1dir , k);
        mov_boot(board ,player, bout2 , bout2dir, k);
        mov_boot(board ,player, bout3 , bout3dir, k);
        mov_boot(board , player,bigboss , bigbossdir , k);
        game = CheckGame(board);
        if(player[0]==bout1[0]&&player[1]==bout1[1] || player[0]==bout2[0]&&player[1]==bout2[1] || player[0]==bout3[0]&&player[1]==bout3[1] || player[0]==bigboss[0]&&player[1]==bigboss[1]){
            game = true;
            x = 1;
        }
        Sleep(50);
        if (GetAsyncKeyState(VK_UP)) {
            playerdir[0]=-1;
        }else if (GetAsyncKeyState(VK_DOWN)) {
            playerdir[0]=1;
        }else{
            playerdir[0]=0;
        }
        if (GetAsyncKeyState(VK_LEFT)) {
           playerdir[1]=-1;
        }else if (GetAsyncKeyState(VK_RIGHT)) {
           playerdir[1]=1;
        }else{
            playerdir[1]=0;
        }
        tabl(board , player , bout1 , bout2 , bout3 , bigboss);
        mov(board , player , playerdir);
        game = CheckGame(board);
        if(player[0]==bout1[0]&&player[1]==bout1[1] || player[0]==bout2[0]&&player[1]==bout2[1] || player[0]==bout3[0]&&player[1]==bout3[1] || player[0]==bigboss[0]&&player[1]==bigboss[1]){
            game = true;
            x = 1;
        }
        k++;
        int g0=0 , pe0=0 , fa0 = 0 , iti0 = 0;
        int g1=0 , pe1=0 , fa1 = 0 , iti1 = 0;
        if(bout1[1]>player[1]){
            g0 = bout1[1];
            pe0 = player[1];
            iti0 = -1;
        }else if(bout1[1]<player[1]){
            g0 = player[1];
            pe0 = bout1[1];
            iti0 = 1;
        }
        if(bout1[0]>player[0]){
            g1 = bout1[0];
            pe1 = player[0];
            iti1 = -1;
        }else if(bout1[0]<player[0]){
            g1 = player[0];
            pe1 = bout1[0];
            iti1 = 1;
        }
        for (int e = pe0; e <g0; e++){
            if(board[player[0]][e] == 0){
                fa0++;
            }
        }
        for (int i = pe1; i <g1; i++){
            if(board[i][player[1]] == 0){
                fa1++;
            }
        }
    } 
        int g0=0 , pe0=0 , fa0 = 0 , iti0 = 0;
        int g1=0 , pe1=0 , fa1 = 0 , iti1 = 0;
        if(bout1[1]>player[1]){
            g0 = bout1[1];
            pe0 = player[1];
            iti0 = -1;
        }else if(bout1[1]<player[1]){
            g0 = player[1];
            pe0 = bout1[1];
            iti0 = 1;
        }
        if(bout1[0]>player[0]){
            g1 = bout1[0];
            pe1 = player[0];
            iti1 = -1;
        }else if(bout1[0]<player[0]){
            g1 = player[0];
            pe1 = bout1[0];
            iti1 = 1;
        }
        for (int e = pe0; e <g0; e++){
            if(board[player[0]][e] == 0){
                fa0++;
            }
        }
        for (int i = pe1; i <g1; i++){
            if(board[i][player[1]] == 0){
                fa1++;
            }
        }
    for(int i=0 ; i<=100 ; i++){
        Sleep(50);
        if (x == 1){
            cout<<i<<" game over u lost"<<endl;
        }else{
            cout<<i<<" game over u win"<<endl;
        }
    }   
    return 0;
}