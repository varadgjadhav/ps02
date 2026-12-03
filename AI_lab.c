
#include <stdio.h>

char a[4][4];

// Check winner
int win(char p)
{
    int i, j, d;
    int r[] = {0, 1, 1, 1};
    int c[] = {1, 0, 1, -1};

    for(i = 0; i < 4; i++)
    {
        for(j = 0; j < 4; j++)
        {
            for(d = 0; d < 4; d++)
            {
                int x = i + 2 * r[d];
                int y = j + 2 * c[d];

                if(x >= 0 && x < 4 && y >= 0 && y < 4)
                {
                    if(a[i][j] == p &&
                       a[i+r[d]][j+c[d]] == p &&
                       a[x][y] == p)
                        return 1;
                }
            }
        }
    }
    return 0;
}

int main()
{
    int i, j, row, col, move = 0;
    char p = 'X';

    // Initialize board
    for(i = 0; i < 4; i++)
        for(j = 0; j < 4; j++)
            a[i][j] = '.';

    while(move < 16)
    {
        // Display board
        for(i = 0; i < 4; i++)
        {
            for(j = 0; j < 4; j++)
                printf("%c ", a[i][j]);
            printf("\n");
        }

        printf("Player %c, enter column (1-4): ", p);
        scanf("%d", &col);
        col--;

        // Check valid column
        if(col < 0 || col >= 4 || a[0][col] != '.')
        {
            printf("Invalid column! Try again.\n");
            continue;
        }

        // Drop piece
        for(row = 3; row >= 0; row--)
        {
            if(a[row][col] == '.')
            {
                a[row][col] = p;
                break;
            }
        }

        move++;

        // Check winner
        if(win(p))
        {
            printf("Player %c wins!\n", p);
            return 0;
        }

        // Change player
        p = (p == 'X') ? 'O' : 'X';
    }

    printf("Game Draw!\n");

    return 0;
}
