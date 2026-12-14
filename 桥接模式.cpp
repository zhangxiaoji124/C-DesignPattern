#include <iostream>
#include <memory>
#include <string>
// 实现部分
class IRenderBackend
{
public:
    virtual ~IRenderBackend() = default;
    virtual std::string api() const = 0;
    virtual void drawRect(int x, int y, int w, int h) = 0;
};

class OpenGLBackend : public IRenderBackend
{
public:
    std::string api() const override
    {
        return "OpenGL";
    }
    void drawRect(int x, int y, int w, int h)
    {
        std::cout << "GL: glDrawArrays quad(" << x << "," << y << " " << w << "x" << h << ")\n";
    }
};

class VulkanBackend : public IRenderBackend
{
public:
    std::string api() const override
    {
        return "Vulkan";
    }
    void drawRect(int x, int y, int w, int h)
    {
        std::cout << "VK: vkCmdDraw quad(" << x << "," << y << " " << w << "x" << h << ")\n";
    }
};

// 抽象部分
class IRenderer
{
public:
    explicit IRenderer(std::shared_ptr<IRenderBackend> b) : backend_(std::move(b)) {}
    virtual ~IRenderer() = default;
    virtual void render() = 0;

protected:
    std::shared_ptr<IRenderBackend> backend_;
};

class videoRender : public IRenderer
{
public:
    using IRenderer::IRenderer;
    void render() override
    {
        std::cout << "[videoRender 通过" << backend_->api() << "]\n";
        backend_->drawRect(0, 0, 1920, 1080);
    }
};

class SceneRender : public IRenderer
{
public:
    using IRenderer::IRenderer;
    void render() override
    {
        std::cout << "[sceneRender 通过" << backend_->api() << "]\n";
        backend_->drawRect(10, 10, 200, 200);
    }
};

int main()
{
    auto gl = std::make_shared<OpenGLBackend>();
    auto vk = std::make_shared<VulkanBackend>();

    videoRender vr(gl);
    SceneRender sr(vk);

    vr.render();
    sr.render();

    videoRender vr2(vk);
    vr2.render();
}