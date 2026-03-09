#ifndef TEXTBOXH
#define TEXTBOXH
using namespace std;
class TextBox
{
private:
    int x;
    int y;
    int width;
    int height;
    int maxWord;    //最长单词个数
    wstring text;   //文本
    bool isSelected;    //是否被选中
    bool showCursor;    //是否显示光标
    int cursorPos;      //光标位置
    COLORREF bkcolor; //背景颜色
    wstring font; //字体
    bool isOnlyNumber; //是否只支持数字输入
public:
    TextBox(int x, int y, int width, int height, int maxWord, COLORREF bkcolor, const wstring& font, bool isOnlyNumber)
        : x(x), y(y), width(width), height(height), maxWord(maxWord), isSelected(false), showCursor(false), cursorPos(0),
        bkcolor(bkcolor), font(font), isOnlyNumber(isOnlyNumber)
    {
    }

    const wstring& getText() const
    {
        return text;
    }

    bool getSelect() const
    {
        return isSelected;
    }

    bool isEmpty() const
    {
        return text.empty();
    }

    void clear()
    {
        text = L"";
    }

    void setText(const wstring& newText)
    {
        text = newText;
        cursorPos = text.length();
    }

    void draw()
    {
        setfillcolor(bkcolor);
        setlinestyle(PS_SOLID);
        if (isSelected)
        {
            setlinecolor(RGB(0, 120, 215));
            fillrectangle(x, y, x + width, y + height);
        }
        else
        {
            setlinecolor(RGB(122, 122, 122));
            fillrectangle(x, y, x + width, y + height);
        }

        settextcolor(BLACK);
        setbkmode(TRANSPARENT);
        settextstyle(height *5 / 6, 0, font.c_str());

        outtextxy(x + 5, y + (height - textheight(font.c_str())) / 2, text.c_str());

        setlinecolor(BLACK);
        if (isSelected && showCursor)
        {
            int cursorX = x + 5 + textwidth(text.substr(0, cursorPos).c_str());
            line(cursorX, y + 2 + height / 8, cursorX, y + height * 7 / 8 - 2);
        }
    }

    bool checkClick(int mouseX, int mouseY)
    {
        if (mouseX >= x && mouseX <= x + width && mouseY >= y && mouseY <= y + height)
        {
            isSelected = true;
            return true;
        }
        else
        {
            isSelected = false;
            cursorPos = text.length();
            return false;
        }
    }

    void keyInput(wchar_t ch)
    {
        if (isSelected)
        {
            switch (ch)
            {
            case '\b':				// 用户按退格键，删掉一个字符
                if (!text.empty() && cursorPos > 0)
                {
                    text.erase(cursorPos - 1, 1);
                    cursorPos--;
                }
                break;
            case '\r':
            case '\n':
                cursorPos = text.length();
                isSelected = false;
                break;
            default:				// 用户按其它键，接受文本输入
                if (isOnlyNumber) //如果只支持数字输入
                {
                    if (text.length() < maxWord&&ch>='0'&&ch<='9')
                    {
                        text.insert(cursorPos, 1, ch);
                        cursorPos++;
                    }
                }
                else //普通情况
                {
                    if (text.length() < maxWord)
                    {
                        text.insert(cursorPos, 1, ch);
                        cursorPos++;
                    }
                }
                
            }
        }
    }

    void updateCursor()
    {
        static DWORD lastTick = GetTickCount();
        DWORD currentTick = GetTickCount();
        if (currentTick - lastTick >= 500) // 每500毫秒切换光标状态
        {
            showCursor = !showCursor;
            lastTick = currentTick;
        }
    }
};
#endif // !TEXTBOXH

