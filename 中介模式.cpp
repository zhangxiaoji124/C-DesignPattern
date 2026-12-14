#include <iostream>
#include <string>
#include <vector>
class PlayerMediator;

class Module
{
public:
    explicit Module(std::string n) : name_(std::move(n)) {}
    virtual ~Module() = default;

    friend class PlayerMediator;

    void setMediator(PlayerMediator *M) { mediator_ = M; }

    virtual void notify(const std::string &event) = 0;

protected:
    PlayerMediator *mediator_ = nullptr;
    std::string name_;
};

class PlayerMediator
{
public:
    void registerModule(Module *m) { modules_.push_back(m); }
    void onEvent(Module *from, const std::string &event)
    {
        std::cout << "[中介]" << from->name_ << "发出事件：" << event << "\n";
        if (event == "EOF")
        {
            std::cout << "[中介]通知:停止渲染+复位音频+更新播放列表\n";
        }
        else if (event == "seek")
        {
            std::cout << "[中介]通知:清空帧缓冲+音频跳转\n";
        }
    }

private:
    std::vector<Module *> modules_;
};

class VideoModule : public Module
{
public:
    using Module::Module;
    void notify(const std::string &event) override
    {
        mediator_->onEvent(this, event);
    }
};
class AudioModule : public Module
{
public:
    using Module::Module;
    void notify(const std::string &event) override
    {
        mediator_->onEvent(this, event);
    }
};
int main()
{
    PlayerMediator med;
    VideoModule video("视频模块");
    AudioModule audio("音频模块");
    med.registerModule(&video);
    med.registerModule(&audio);
    video.setMediator(&med);
    audio.setMediator(&med);
    video.notify("EOF"); // 视频模块不需要知道音频模块的存在
    audio.notify("seek");
}