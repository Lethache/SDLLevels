#ifndef SPRITEANIM_H
#define SPRITEANIM_H

#include "Resource.h"

class SpriteAnim : public Resource
{
public:
    SpriteAnim();
    virtual ~SpriteAnim();

    short GetClipCurrent() const { return (short)m_clipCurrent; }

    void Serialize(std::ostream& _stream) override;
    void Deserialize(std::istream& _stream) override;
    void ToString() override;

    void ClearMemory();

    void Create(short _clipStart, short _clipCount, float _clipSpeed, bool _loop = true);
    void Update(float _deltaTime);

    void Restart();
    bool IsFinished() const { return m_finished; }

    static ObjectPool<SpriteAnim>* Pool;

private:
    short m_clipStart;
    short m_clipCount;
    short m_clipEnd;

    float m_clipCurrent;
    float m_clipSpeed;

    bool  m_loop;
    bool  m_finished;
};

#endif
