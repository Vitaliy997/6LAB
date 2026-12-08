#ifndef TEXTFILEEDITOR_H
#define TEXTFILEEDITOR_H

#include <fstream>
#include <string>
#include <stdexcept>

// ---------- Завдання 2 ----------
// Шаблонний клас для видалення із текстового файлу заданої стрічки із заданої позиції.
// Параметр шаблону StrT – тип рядка (std::string, std::wstring); тип символу
// береться з нього: StrT::value_type (char, wchar_t).
// Позиції нумеруються з 1, як їх сприймає людина.
template <class StrT>
class TextFileEditor {
public:
    typedef typename StrT::value_type CharT;

    // Статичне поле: окреме для кожного екземпляра шаблону
    static int removalCount;

private:
    std::string filename;

    StrT readAll() const;
    void writeAll(const StrT& text) const;

public:
    explicit TextFileEditor(const std::string& fname) : filename(fname) {}
    const std::string& getFileName() const { return filename; }

    void create(const StrT& text) const;                          // створити / перезаписати файл
    bool removeAt(std::size_t position, const StrT& str) const;   // позиція в усьому файлі
    bool removeInLine(std::size_t lineNumber, std::size_t position,
        const StrT& str) const;                     // рядок + позиція в ньому
    std::size_t lineCount() const;
};

// Статичні дані визначаються в тому самому файлі, де оголошено шаблон
template <class StrT>
int TextFileEditor<StrT>::removalCount = 0;

template <class StrT>
StrT TextFileEditor<StrT>::readAll() const {
    std::basic_ifstream<CharT> in(filename.c_str());
    if (!in.is_open())
        throw std::runtime_error("Не вдалося відкрити файл для читання: " + filename);
    StrT text;
    CharT ch;
    while (in.get(ch)) text.push_back(ch);
    return text;
}

template <class StrT>
void TextFileEditor<StrT>::writeAll(const StrT& text) const {
    std::basic_ofstream<CharT> out(filename.c_str(), std::ios::out | std::ios::trunc);
    if (!out.is_open())
        throw std::runtime_error("Не вдалося відкрити файл для запису: " + filename);
    out.write(text.c_str(), static_cast<std::streamsize>(text.size()));
    if (!out)
        throw std::runtime_error("Помилка запису у файл: " + filename);
}

template <class StrT>
void TextFileEditor<StrT>::create(const StrT& text) const {
    writeAll(text);
}

template <class StrT>
bool TextFileEditor<StrT>::removeAt(std::size_t position, const StrT& str) const {
    if (position == 0)
        throw std::out_of_range("Позиції нумеруються з 1");
    if (str.empty())
        throw std::invalid_argument("Рядок для видалення порожній");

    StrT text = readAll();
    std::size_t idx = position - 1;
    if (idx >= text.size())
        throw std::out_of_range("Позиція виходить за межі файлу");

    if (text.compare(idx, str.size(), str) != 0)
        return false;                       // у цій позиції заданого рядка немає

    text.erase(idx, str.size());
    writeAll(text);
    ++removalCount;
    return true;
}

template <class StrT>
bool TextFileEditor<StrT>::removeInLine(std::size_t lineNumber, std::size_t position,
    const StrT& str) const {
    if (lineNumber == 0 || position == 0)
        throw std::out_of_range("Рядки й позиції нумеруються з 1");
    if (str.empty())
        throw std::invalid_argument("Рядок для видалення порожній");

    StrT text = readAll();

    // знаходимо початок потрібного рядка
    std::size_t start = 0;
    for (std::size_t ln = 1; ln < lineNumber; ++ln) {
        std::size_t nl = text.find(CharT('\n'), start);
        if (nl == StrT::npos)
            throw std::out_of_range("У файлі немає рядка з таким номером");
        start = nl + 1;
    }
    if (start >= text.size())
        throw std::out_of_range("У файлі немає рядка з таким номером");

    std::size_t end = text.find(CharT('\n'), start);
    if (end == StrT::npos) end = text.size();

    std::size_t idx = start + position - 1;
    if (idx >= end)
        throw std::out_of_range("Позиція виходить за межі рядка");

    if (idx + str.size() > end || text.compare(idx, str.size(), str) != 0)
        return false;

    text.erase(idx, str.size());
    writeAll(text);
    ++removalCount;
    return true;
}

template <class StrT>
std::size_t TextFileEditor<StrT>::lineCount() const {
    StrT text = readAll();
    if (text.empty()) return 0;
    std::size_t n = 0;
    for (std::size_t i = 0; i < text.size(); ++i)
        if (text[i] == CharT('\n')) ++n;
    if (text[text.size() - 1] != CharT('\n')) ++n;   // останній рядок без переведення рядка
    return n;
}

#endif
