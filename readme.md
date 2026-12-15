# CTF Tasks

Коллекция авторских тасков для CTF-соревнований (Reverse Engineering, OSINT и др.).

## Список тасков

| Таск | Категория | Сложность | Файлы |
| :--- | :--- | :--- | :--- |
| [**300**](./300/) | Misc / OSINT | Medium | `readme.md` |
| [**Maze**](./Maze/) | Reverse | Easy / Medium | `labirint.exe`, `labirint.cpp`, `readme.md` |
| [**Opcode Garden**](./Opcode%20Garden/) | Reverse | Medium / Hard | `OpcodeGarden.exe`, `OpcodeGarden.cpp`, `h.h`, `readme.md` |
| [**not_what_they_seem**](./not_what_they_seem/) | OSINT / Forensics | Medium | `case_89-0417_v2.pdf`, `readme.md` |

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
