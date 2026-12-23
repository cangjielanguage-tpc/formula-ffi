// 测试用的字体和文字排版：引擎在解析公式、构造排版盒子时会创建字体和文字排版对象，
// 测试不需要真实的字体和绘制，所以这里全部给出空实现，排版结果都是 0 尺寸。
#include "graphic/graphic.h"

using namespace std;
using namespace tex;

namespace {

class Font_none : public Font {
public:
    float getSize() const override {
        return 1.f;
    }

    sptr<Font> deriveFont(int style) const override {
        return sptr<Font>(new Font_none());
    }

    bool operator==(const Font& f) const override {
        return false;
    }

    bool operator!=(const Font& f) const override {
        return !(*this == f);
    }
};

class TextLayout_none : public TextLayout {
public:
    void getBounds(_out_ Rect& bounds) override {
        bounds.x = bounds.y = bounds.w = bounds.h = 0.f;
    }

    void draw(Graphics2D& g2, float x, float y) override {}
};

}  // namespace

namespace tex {

Font* Font::create(const string& file, float size) {
    return new Font_none();
}

sptr<Font> Font::_create(const string& name, int style, float size) {
    return sptr<Font>(new Font_none());
}

sptr<TextLayout> TextLayout::create(const wstring& src, const sptr<Font>& font) {
    return sptr<TextLayout>(new TextLayout_none());
}

}  // namespace tex
