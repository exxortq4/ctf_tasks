# CTF Tasks

Коллекция авторских тасков для CTF-соревнований (Reverse Engineering, OSINT и др.).

## Структура репозитория
Каждая папка содержит отдельный таск:
- `readme.md` — легенда, описание и условия задачи.
- Исходный код (`.cpp`, `.h`), скомпилированные бинарники (`.exe`) или дополнительные материалы (`.pdf`).

## Сборка (для Reverse-тасков)

Исходники можно собрать под Windows с помощью **x64 Native Tools Command Prompt for VS** или **g++**.

### x64 Native Tools Command Prompt (MSVC)
```cmd
cl /EHsc Maze\labirint.cpp
cl /EHsc "Opcode Garden\OpcodeGarden.cpp"
