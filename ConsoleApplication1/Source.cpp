#include <iostream>
#include <windows.h>

int WINAPI WinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPSTR lpCmdLine, _In_ int nCmdShow)
{
    // Включаем русский язык в консоли
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    // Выводим текст
    std::cout << "Я тебя люблю!" << std::endl;

    return 0;
}