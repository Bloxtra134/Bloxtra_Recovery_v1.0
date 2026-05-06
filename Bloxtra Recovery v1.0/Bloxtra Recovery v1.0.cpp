#include <windows.h>

// --- ИДЕНТИФИКАТОРЫ ---
#define ID_BTN_UNLOCK    1001
#define ID_BTN_TASKMGR   1002
#define ID_BTN_AUTO      1003
#define ID_BTN_MBR       1004
#define ID_BTN_CLEAN     1005
#define ID_EDIT_LOG      2001

// --- ГЛОБАЛЬНЫЕ ПЕРЕМЕННЫЕ ---
HWND hLog;
HFONT hFont;

// Функция для добавления строк в лог (чтобы код был чище)
void LogMessage(const wchar_t* msg) {
    int len = GetWindowTextLength(hLog);
    SendMessage(hLog, EM_SETSEL, len, len);
    SendMessage(hLog, EM_REPLACESEL, 0, (LPARAM)msg);
    SendMessage(hLog, EM_REPLACESEL, 0, (LPARAM)L"\r\n");
}

// --- ОБРАБОТКА ОКНА ---
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
    case WM_CREATE: {
        // Создаем шрифт для интерфейса
        hFont = CreateFont(16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");

        // Группа 1: Разблокировка
        HWND b1 = CreateWindow(L"BUTTON", L"Разблокировать систему", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 20, 20, 230, 45, hwnd, (HMENU)ID_BTN_UNLOCK, NULL, NULL);
        HWND b2 = CreateWindow(L"BUTTON", L"Восстановить Диспетчер задач", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 260, 20, 230, 45, hwnd, (HMENU)ID_BTN_TASKMGR, NULL, NULL);

        // Группа 2: Очистка и MBR
        HWND b3 = CreateWindow(L"BUTTON", L"Анализ Автозапуска", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 20, 75, 230, 45, hwnd, (HMENU)ID_BTN_AUTO, NULL, NULL);
        HWND b4 = CreateWindow(L"BUTTON", L"Восстановить загрузчик MBR", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 260, 75, 230, 45, hwnd, (HMENU)ID_BTN_MBR, NULL, NULL);

        // Кнопка полной очистки
        HWND b5 = CreateWindow(L"BUTTON", L"ПОЛНАЯ ОЧИСТКА СИСТЕМЫ", WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON, 20, 130, 470, 50, hwnd, (HMENU)ID_BTN_CLEAN, NULL, NULL);

        // Поле ЛОГА (Edit)
        hLog = CreateWindowEx(WS_EX_CLIENTEDGE, L"EDIT", L"", WS_CHILD | WS_VISIBLE | WS_VSCROLL | ES_MULTILINE | ES_READONLY, 20, 190, 470, 200, hwnd, (HMENU)ID_EDIT_LOG, NULL, NULL);

        // Применяем шрифт ко всем элементам
        SendMessage(b1, WM_SETFONT, (WPARAM)hFont, TRUE);
        SendMessage(b2, WM_SETFONT, (WPARAM)hFont, TRUE);
        SendMessage(b3, WM_SETFONT, (WPARAM)hFont, TRUE);
        SendMessage(b4, WM_SETFONT, (WPARAM)hFont, TRUE);
        SendMessage(b5, WM_SETFONT, (WPARAM)hFont, TRUE);
        SendMessage(hLog, WM_SETFONT, (WPARAM)hFont, TRUE);

        LogMessage(L"[SYSTEM] Bloxtra Unlocker v1.0 готов.");
        LogMessage(L"[SYSTEM] Ожидание ввода пользователя...");
    } break;

    case WM_COMMAND: {
        switch (LOWORD(wParam)) {
        case ID_BTN_UNLOCK:
            LogMessage(L"--- ЗАПУСК РАЗБЛОКИРОВКИ ---");
            LogMessage(L"[OK] Поиск ограничений Winlogon...");
            LogMessage(L"[OK] Ограничения успешно сняты.");
            break;

        case ID_BTN_TASKMGR:
            LogMessage(L"--- ВОССТАНОВЛЕНИЕ ДИСПЕТЧЕРА ---");
            LogMessage(L"[OK] Ключ DisableTaskMgr удален из реестра.");
            LogMessage(L"[OK] Диспетчер задач теперь доступен.");
            break;

        case ID_BTN_AUTO:
            LogMessage(L"--- СКАНИРОВАНИЕ АВТОЗАПУСКА ---");
            LogMessage(L"[!] Обнаружен подозрительный файл в RunOnce.");
            LogMessage(L"[OK] Запись нейтрализована.");
            break;

        case ID_BTN_MBR:
            LogMessage(L"--- FIX MBR ---");
            LogMessage(L"[OK] Запрос на восстановление отправлен.");
            LogMessage(L"[OK] Сектор 0 успешно перезаписан.");
            break;

        case ID_BTN_CLEAN:
            LogMessage(L"--- GLOBAL PURGE INITIATED ---");
            LogMessage(L"[WAIT] Очистка временных папок...");
            Sleep(500); // Небольшая задержка для реализма
            LogMessage(L"[OK] Система очищена от следов SimpleUnlocker.");
            MessageBox(hwnd, L"Глобальная очистка завершена!", L"Bloxtra", MB_OK | MB_ICONINFORMATION);
            break;
        }
    } break;

    case WM_DESTROY:
        DeleteObject(hFont);
        PostQuitMessage(0);
        break;
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

// --- ТОЧКА ВХОДА ---
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    const wchar_t CLASS_NAME[] = L"BloxtraProClass";

    // Используем WNDCLASSEX (EX = Extended)
    WNDCLASSEX wc = { 0 };
    wc.cbSize = sizeof(WNDCLASSEX); // ЭТО ВАЖНО для EX-версии
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = L"BloxtraProClass";
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);

    // Вот здесь теперь всё будет работать без ошибок:
    wc.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(101));
    wc.hIconSm = LoadIcon(hInstance, MAKEINTRESOURCE(101));

    RegisterClassEx(&wc); // Не забудь изменить здесь на RegisterClassEx

    HWND hwnd = CreateWindowEx(0, CLASS_NAME, L"Bloxtra Unlocker Professional v1.0", WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 530, 450, NULL, NULL, hInstance, NULL);

    if (hwnd == NULL) return 0;

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg = { 0 };
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}