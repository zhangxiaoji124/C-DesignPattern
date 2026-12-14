#include <iostream>
#include <memory>
#include <string>
class PlayerContext;

class PlayerState
{
public:
    virtual ~PlayerState() = default;
    virtual std::string name() const = 0;
    virtual void play(PlayerContext &) {}
    virtual void pause(PlayerContext &) {}
    virtual void stop(PlayerContext &) {}
    virtual void seek(PlayerContext &, int) {}
};
// 上下文：表示持有的当前状态，所有操作未落给他
class PlayerContext
{
public:
    explicit PlayerContext(std::shared_ptr<PlayerState> s) : state_(std::move(s)) {};
    void setState(std::shared_ptr<PlayerState> s)
    {
        std::cout << "状态转移:" << state_->name() << "->" << s->name() << "\n";
        state_ = std::move(s);
    }
    std::string StateName() const { return state_->name(); }

    void play() { state_->play(*this); }
    void pause() { state_->pause(*this); }
    void stop() { state_->stop(*this); }
    void seek(int ms) { state_->seek(*this, ms); }

private:
    std::shared_ptr<PlayerState> state_;
};

class StopState;
class PlayingState;
class PauseState;

class StopState : public PlayerState
{
public:
    std::string name() const override { return "stopped"; }
    void play(PlayerContext &ctx) override;
};

class PlayingState : public PlayerState
{
public:
    std::string name() const override { return "Playing"; }
    void pause(PlayerContext &ctx) override;
    void stop(PlayerContext &ctx) override;
    void seek(PlayerContext &ctx, int ms) override
    {
        std::cout << "  [Playing]支持跳转，执行seek(" << ms << ")\n";
    }
};

class PausedState : public PlayerState
{
public:
    std::string name() const override { return "Paused"; }
    void play(PlayerContext &ctx) override;
    void stop(PlayerContext &ctx) override;
    void seek(PlayerContext &ctx, int ms) override
    {
        std::cout << " [Pause]支持跳转，执行seek(" << ms << ")\n";
    }
};

void StopState::play(PlayerContext &ctx)
{
    std::cout << " [Stop] 开始播放\n";
    ctx.setState(std::make_shared<PlayingState>());
}

void PlayingState::pause(PlayerContext &ctx)
{
    std::cout << " [Playing]暂停\n";
    ctx.setState(std::make_shared<PausedState>());
}

void PlayingState::stop(PlayerContext &ctx)
{
    std::cout << " [Playing]停止\n";
    ctx.setState(std::make_shared<StopState>());
}

void PausedState::play(PlayerContext &ctx)
{
    std::cout << " [Paused]恢复播放\n";
    ctx.setState(std::make_shared<PlayingState>());
}

void PausedState::stop(PlayerContext &ctx)
{
    std::cout << " [Paused]停止\n";
    ctx.setState(std::make_shared<StopState>());
}

int main()
{
    PlayerContext player(std::make_shared<StopState>());
    player.play();      // Stopped -> Playing
    player.seek(30000); // Playing 允许
    player.pause();     // Playing -> Paused
    player.pause();     // Paused 忽略（无操作）
    player.seek(60000); // Paused 允许
    player.play();      // Paused -> Playing
    player.stop();      // Playing -> Stopped
    std::cout << "最终状态: " << player.StateName() << "\n";
}
