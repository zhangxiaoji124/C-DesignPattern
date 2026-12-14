#include <iostream>
#include <memory>
#include <stack>

class PlayerMemento
{
public:
    PlayerMemento(int pos, int vol, bool muted) : position_(pos), volume_(vol), muted_(muted) {}
    int position() const { return position_; }
    int volume() const { return volume_; }
    int muted() const { return muted_; }

private:
    int position_;
    int volume_;
    bool muted_;
};

class Player
{
public:
    void play() { playing_ = true; }
    void pause() { playing_ = false; }
    void seekTo(int pos) { position_ = pos; }
    void setVolume(int v) { volume_ = v; }
    void setMuted(int m) { muted_ = m; }

    std::unique_ptr<PlayerMemento> save() const
    {
        return std::make_unique<PlayerMemento>(position_, volume_, muted_);
    }

    void restore(const PlayerMemento &m)
    {
        position_ = m.position();
        volume_ = m.volume();
        muted_ = m.muted();
    }

    void describe() const
    {
        std::cout << "位置=" << position_ << "ms 音量=" << volume_ << (muted_ ? "静音" : "") << (playing_ ? "播放中" : "已暂停") << "\n";
    }

private:
    bool playing_ = false;
    int position_ = 0;
    int volume_ = 70;
    bool muted_ = false;
};

class SessionHistory
{
public:
    void push(std::unique_ptr<PlayerMemento> m) { stack_.push(std::move(m)); }
    std::unique_ptr<PlayerMemento> pop()
    {
        if (stack_.empty())
            return nullptr;
        auto m = std::move(stack_.top());
        stack_.pop();
        return m;
    }

private:
    std::stack<std::unique_ptr<PlayerMemento>> stack_;
};

int main()
{
    Player player;
    SessionHistory history;
    player.play();
    player.seekTo(15000);
    player.setVolume(80);
    history.push(player.save()); // 快照 1
    player.describe();
    player.seekTo(120000);
    player.setMuted(true);
    std::cout << "--- 用户误操作后 ---\n";
    player.describe();
    player.restore(*history.pop()); // 回滚到快照 1
    std::cout << "--- 回滚后 ---\n";
    player.describe();
}