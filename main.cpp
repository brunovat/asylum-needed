#include <iostream>

#include "Game.h"

#ifdef _WIN32
#include <windows.h>
#endif

// TIP To <b>Run</b> code, press <shortcut actionId="Run"/> or click the <icon src="AllIcons.Actions.Execute"/> icon in the gutter.

int main() {
#ifdef _WIN32
    // The map uses UTF-8 block characters (▓). Without this,
    // Windows consoles render them using the system's legacy
    // code page instead, which turns them into mojibake.
    SetConsoleOutputCP(CP_UTF8);

    // Give the console enough room that a full render (title +
    // room info + player stats + logs + choices + map) never has
    // to scroll mid-draw. Without this, once a frame has enough
    // lines to fill the window, printing the rest keeps scrolling
    // the console, which pushes the title and map (printed first)
    // off the top before the frame finishes — instead of the
    // choices simply extending further down.
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE)
    {
        // Shrink the window first: Windows refuses to shrink the
        // buffer below the current window size.
        SMALL_RECT minWindow = {0, 0, 1, 1};
        SetConsoleWindowInfo(hOut, TRUE, &minWindow);

        COORD bufferSize = {130, 50};
        SetConsoleScreenBufferSize(hOut, bufferSize);

        SMALL_RECT windowSize = {0, 0, static_cast<SHORT>(bufferSize.X - 1), static_cast<SHORT>(bufferSize.Y - 1)};
        SetConsoleWindowInfo(hOut, TRUE, &windowSize);
    }
#endif

    Game game = Game();
    game.Run();

    return 0;
}