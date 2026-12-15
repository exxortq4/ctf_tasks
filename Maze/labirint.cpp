#include <cstdint>
#include <iostream>
#include <string>
using namespace std;

int main()
{
    unsigned char maze[10][10];
    const uint16_t rows[10] = {
        0x15B, 0x02D, 0x04E, 0x184, 0x2DE,
        0x1C4, 0x3A6, 0x16E, 0x354, 0x2AA
    };

    for (int y = 0; y < 10; ++y) {
        uint16_t row = rows[y] ^ 0x2A5;
        for (int x = 0; x < 10; ++x) {
            maze[y][x] = static_cast<unsigned char>((row >> x) & 1);
        }
    }
    maze[4][9] = 2; 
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