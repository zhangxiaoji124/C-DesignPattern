#include <iostream>
#include <memory>
#include <unordered_map>
#include <vector>

// 把对象的内部状态可共享，外部状态分离

class ParticleAppearance
{
public:
    ParticleAppearance(int tex, int size, int blend) : textureId_(tex), size_(size), blend_(blend)
    {
        std::cout << "创建外观：纹理#" << tex << "大小：" << size << " 混合" << blend << "\n";
    }
    void draw(int x, int y, int vx, int vy) const
    {
        std::cout << " 绘制于(" << x << "," << y << ") v=("
                  << vx << "," << vy << ") 纹理#" << textureId_ << "\n";
    }

private:
    int textureId_;
    int size_;
    int blend_;
};

// 享元工厂，保证对象只使用一次外观
class AppearanceFactory
{
public:
    const ParticleAppearance &get(int tex, int size, int blend)
    {
        uint64_t key = ((uint16_t)tex << 32) | ((uint64_t)size << 16) | blend;
        auto it = pool_.find(key);
        if (it != pool_.end())
        {
            return *it->second;
        }
        auto p = std::make_unique<ParticleAppearance>(tex, size, blend);
        auto &ref = *p;
        pool_[key] = std::move(p);
        return ref;
    }

private:
    std::unordered_map<uint64_t, std::unique_ptr<ParticleAppearance>> pool_;
};
int main()
{
    AppearanceFactory factory;
    struct Particle
    {
        const ParticleAppearance *look;
        int x, y, vx, vy;
    };
    std::vector<Particle> particles;
    for (int i = 0; i < 100000; ++i)
    {
        // 100 万粒子只分 2 种外观！
        auto &look = (i % 2) ? factory.get(3, 16, 1)
                             : factory.get(7, 8, 0);
        particles.push_back({&look, i % 1000, i % 800, 1, -1});
    }
    std::cout << "粒子总数: " << particles.size() << "\n";
    std::cout << "实际创建的外观对象: 2 个（见上方日志）\n";
    particles[0].look->draw(1, 2, 3, 4);
}