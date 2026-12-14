#include <iostream>
#include <string>

namespace sdl
{
    struct SDL_Texture
    {
        int w, h;
        std::string name;
    };
    SDL_Texture *SDL_CreateTexture(int w, int h)
    {
        return new SDL_Texture{w, h, "SDL"};
    }
    void SDL_Upload(SDL_Texture *t, const void *data, int size)
    {
        std::cout << "SDL_Upload:" << size << "bytes->" << t->name << "\n";
    }
    void SDL_Render(SDL_Texture *t) { std::cout << "SDL_Render" << t->name << "\n"; }
}

class ITexture
{
public:
    virtual ~ITexture() = default;
    virtual void upload(const void *data, int size) = 0;
    virtual void bind() = 0;
};

class SDLTextureAdapter : public ITexture
{
public:
    explicit SDLTextureAdapter(int w, int h) : tex_(sdl::SDL_CreateTexture(w, h)) {};
    ~SDLTextureAdapter() override { delete tex_; }

    void upload(const void *data, int size) override
    {
        sdl::SDL_Upload(tex_, data, size);
    }
    void bind() override
    {
        sdl::SDL_Render(tex_);
    }

private:
    sdl::SDL_Texture *tex_;
};

void renderFrame(ITexture &t, const void *pixels, int size)
{
    t.upload(pixels, size);
    t.bind();
}

int main()
{
    SDLTextureAdapter tex(1920, 1080);
    unsigned char frame[4] = {0};
    renderFrame(tex, frame, 4);
}