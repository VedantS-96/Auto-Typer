#include <stdio.h>
#include <windows.h>

void typeUnicode(wchar_t ch)
{
    INPUT input[2] = {0};

    input[0].type = INPUT_KEYBOARD;
    input[0].ki.wScan = ch;
    input[0].ki.dwFlags = KEYEVENTF_UNICODE;

    input[1].type = INPUT_KEYBOARD;
    input[1].ki.wScan = ch;
    input[1].ki.dwFlags = KEYEVENTF_UNICODE | KEYEVENTF_KEYUP;

    SendInput(2, input, sizeof(INPUT));
}

int main()
{
    FILE *file;
    wchar_t ch;

    file = fopen("text.txt", "r");

    if (file == NULL)
    {
        printf("text.txt not found\n");
        return 0;
    }

    printf("Click textbox in 7 seconds...\n");
    Sleep(7000);

    while ((ch = fgetc(file)) != EOF)
    {
        if (ch == '\n')
        {
            INPUT input[2] = {0};

            input[0].type = INPUT_KEYBOARD;
            input[0].ki.wVk = VK_RETURN;

            input[1].type = INPUT_KEYBOARD;
            input[1].ki.wVk = VK_RETURN;
            input[1].ki.dwFlags = KEYEVENTF_KEYUP;

            SendInput(2, input, sizeof(INPUT));
        }
        else
        {
            typeUnicode(ch);
        }

        Sleep(15);
    }

    fclose(file);

    printf("Typing finished\n");
}