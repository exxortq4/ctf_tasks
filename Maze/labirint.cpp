#include <iostream>
#include <string>
using namespace std;

int main()
{
    static const unsigned char maze[10][10] = {
        { 0, 1, 1, 1, 1, 1, 1, 1, 1, 1 },
        { 0, 0, 0, 1, 0, 0, 0, 1, 0, 1 },
        { 1, 1, 0, 1, 0, 1, 1, 1, 0, 1 },
        { 1, 0, 0, 0, 0, 1, 0, 0, 1, 1 },
        { 1, 1, 0, 1, 1, 1, 1, 0, 0, 2 },
        { 1, 0, 0, 0, 0, 1, 1, 0, 1, 1 },
        { 1, 1, 0, 0, 0, 0, 0, 0, 1, 0 },
        { 1, 1, 0, 1, 0, 0, 1, 1, 1, 1 },
        { 1, 0, 0, 0, 1, 1, 1, 1, 1, 0 },
        { 1, 1, 1, 1, 0, 0, 0, 0, 0, 0 },
    }; 
    int x = 0, y = 0;
    string userinput = "";
    cout << "Welcome to the binary labyrinth. The only way out is to find the path in memory." << endl;
    cout << "3nt3r y0ur s0lu1on wAy (using w|a|s|d)" << endl;
    cin >> userinput;
    for (char ch : userinput)
    {
        ch = (char)tolower((unsigned char)ch);
        if (ch == 'w') { y -= 1; }  
        if (ch == 's') { y += 1; }   
        if (ch == 'a') { x -= 1; }
        if (ch == 'd') { x += 1; }
        if (x < 0 || x > 9 || y < 0 || y > 9 || maze[y][x] == 1)
        {
            cout << "wrong :(" << endl;
            return 0;
        }
        if(maze[y][x] == 2)
        {
            cout << "Good job!\nflag{" << userinput << "}" << endl;
            return 0;   
        }
        
    }
     
}