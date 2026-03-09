#ifndef BUTTONH
#define BUTTONH
using namespace std;
// 和按钮本身无关,需要使用drawAlpha函数
#define WIDTH 1080  //窗口宽度 
#define HEIGHT 720  //窗口高度
const int border_width = 2;
// 绘图函数，补充透明度 AA
void putImageAlpha(IMAGE* image, int x, int y, int width, int height, int pic_x, int pic_y, double AA = 1, bool isOver= false)
{
    // 变量初始化
    DWORD* dst = GetImageBuffer();			// GetImageBuffer() 函数，用于获取绘图设备的显存指针， EasyX 自带
    DWORD* draw = GetImageBuffer();
    DWORD* src = GetImageBuffer(image);		// 获取 picture 的显存指针
    int imageWidth = image->getwidth();		// 获取图片宽度
    int imageHeight = image->getheight();	// 获取图片宽度
    int dstX = 0;							// 在 绘图区域 显存里像素的角标
    int srcX = 0;							// 在 image 显存里像素的角标
    // 实现透明贴图 公式： Cp=αp*FP+(1-αp)*BP ， 贝叶斯定理来进行点颜色的概率计算
    for (int iy = 0; iy < height; iy++)
    {
        for (int ix = 0; ix < width; ix++)
        {
            // 防止越界
            if (ix + pic_x >= 0 && ix + pic_x < imageWidth && iy + pic_y >= 0 && iy + pic_y < imageHeight &&
                ix + x >= 0 && ix + x < WIDTH && iy + y >= 0 && iy + y < HEIGHT)
            {
                // 获取像素角标
                int srcX = (ix + pic_x) + (iy + pic_y) * imageWidth;
                dstX = (ix + x) + (iy + y) * WIDTH;
                int sa, sr, sg, sb;
                sa = ((src[srcX] & 0xff000000) >> 24) * AA;			// 0xAArrggbb; AA 是透明度
                sr = ((src[srcX] & 0xff0000) >> 16);				// 获取 RGB 里的 R
                sg = ((src[srcX] & 0xff00) >> 8);					// G
                sb = src[srcX] & 0xff;                              // B               						
                // 设置对应的绘图区域像素信息
                int dr, dg, db;
                if (!isOver)
                {
                    dr = ((dst[dstX] & 0xff0000) >> 16);
                    dg = ((dst[dstX] & 0xff00) >> 8);
                    db = dst[dstX] & 0xff;
                }
                else
                {
                    if (ix >= 0 && ix <= border_width && iy % (height / 8) != 0 ||
                        iy >= 0 && iy <= border_width && ix % (width / 8) != 0 ||
                        ix >= width - border_width - 1 && ix < width && iy % (height / 8) != 0 ||
                        iy >= height - border_width - 1 && iy < height && ix % (width / 8) != 0)
                    {
                        dr = 128;
                        dg = 128;
                        db = 128;
                    }
                    else
                    {
                        dr = ((dst[dstX] & 0xff0000) >> 16);
                        dg = ((dst[dstX] & 0xff00) >> 8);
                        db = dst[dstX] & 0xff;
                    }
                }
                

                draw[dstX] = ((sr * sa / 255 + dr * (255 - sa) / 255) << 16)  //公式： Cp=αp*FP+(1-αp)*BP  ； αp=sa/255 , FP=sr , BP=dr
                    | ((sg * sa / 255 + dg * (255 - sa) / 255) << 8)         //αp=sa/255 , FP=sg , BP=dg
                    | (sb * sa / 255 + db * (255 - sa) / 255);              //αp=sa/255 , FP=sb , BP=db
            }
        }
    }
}
//图片按钮 不加以文字说明
class ImgButton
{
private:
    int x;
    int y;
    int width;
    int height;
    IMAGE curImg;
    int AA; //透明度
    bool isMouseOver;
    bool isLeftDown;
    function<void()> onClick;
public:
    //特殊图片式button 无文字 无颜色变化 只有图片
    ImgButton(int _x, int _y, int _width, int _height, IMAGE _curImg, const function<void()>& _onClick)
        :x(_x), y(_y), width(_width), height(_height), curImg(_curImg),  onClick(_onClick), AA(1.0f), isLeftDown(false),isMouseOver(false){}
    void checkMouseOver(int mouseX, int mouseY)
    {
        isMouseOver = (mouseX >= x && mouseX <= x + width && mouseY >= y && mouseY <= y + height);
        
    } 
    bool checkClickDown(int mouseX, int mouseY)
    {
        if (mouseX >= x && mouseX <= x + width && mouseY >= y && mouseY <= y + height)
        {
            isLeftDown = true;
            return true;
        }
        return false;
    }
    bool checkClickUp(int mouseX, int mouseY)
    {
        if (isLeftDown && mouseX >= x && mouseX <= x + width && mouseY >= y && mouseY <= y + height)
        {
            onClick();
            isMouseOver = false;
            isLeftDown = false;
            return true;
        }
        isLeftDown = false;
        return false;
    }
    void draw()
    {
        putImageAlpha(&curImg, x, y, width, height, 0, 0, AA, isMouseOver);
        //cout << "aaa" << endl;
    }
};
class Button
{
private:
    int x;
    int y;
    int width;
    int height;
    float scale;
    bool isMouseOver;
    COLORREF mouseOverLineColor; //鼠标悬停线的颜色
    COLORREF LineColor; //非悬停线的颜色
    COLORREF mouseOverBtnColor; //鼠标悬停按钮颜色
    COLORREF BtnColor; //非悬停按钮颜色
    wstring text; // 按钮文本
    wstring font; // 按钮字体
    int textSize; //按钮字体大小
    int isLeftDown = false; //判断左键是否被按下
    function<void()> onClick;
    

public:
    Button(int x, int y, int width, int height, const wstring& text, const function<void()>& onClick, COLORREF mouseOverLineColor
        , COLORREF LineColor, COLORREF mouseOverBtnColor, COLORREF BtnColor, const wstring& font, int textSize)
        : x(x), y(y), width(width), height(height), text(text), font(font), textSize(textSize), onClick(onClick), scale(1.0f), isMouseOver(false),
        mouseOverBtnColor(mouseOverBtnColor), BtnColor(BtnColor), mouseOverLineColor(mouseOverLineColor), LineColor(LineColor){}
   

    void checkMouseOver(int mouseX, int mouseY)
    {
        isMouseOver = (mouseX >= x && mouseX <= x + width && mouseY >= y && mouseY <= y + height);

        if (isMouseOver) {
            scale = 0.95f;
        }
        else {
            scale = 1.0f;
        }
    }
    bool checkClickDown(int mouseX, int mouseY)
    {
        if (mouseX >= x && mouseX <= x + width && mouseY >= y && mouseY <= y + height)
        {
            isLeftDown = true;
            return true;
        }
        return false;
    }
    bool checkClickUp(int mouseX, int mouseY)
    {
        if (isLeftDown && mouseX >= x && mouseX <= x + width && mouseY >= y && mouseY <= y + height)
        {
            onClick();
            isMouseOver = false;
            scale = 1.0f;
            isLeftDown = false;
            return true;
        }
        isLeftDown = false;
        return false;
    }
    

    void draw()
    {
        int scaledWidth = width * scale;
        int scaledHeight = height * scale;
        int scaledX = x + (width - scaledWidth) / 2;
        int scaledY = y + (height - scaledHeight) / 2;
        setlinestyle(PS_SOLID);
        if (isMouseOver)
        {
            setlinecolor(mouseOverLineColor);
            setfillcolor(mouseOverBtnColor);

        }
        else
        {
            setlinecolor(LineColor);
            setfillcolor(BtnColor);
        }

        fillroundrect(scaledX, scaledY, scaledX + scaledWidth, scaledY + scaledHeight, 20, 20);
        settextcolor(BLACK);
        setbkmode(TRANSPARENT);
        settextstyle(textSize * scale, 0, font.c_str());
        int textX = scaledX + (scaledWidth - textwidth(text.c_str())) / 2;
        int textY = scaledY + (scaledHeight - textheight(font.c_str())) / 2;
        outtextxy(textX, textY, text.c_str());
    }
};
#endif // !BUTTONH

