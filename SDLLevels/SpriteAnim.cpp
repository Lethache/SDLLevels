#include "SpriteAnim.h"

ObjectPool<SpriteAnim>* SpriteAnim::Pool = nullptr;

SpriteAnim::SpriteAnim()
{
    ClearMemory();
}

SpriteAnim::~SpriteAnim()
{
}

void SpriteAnim::Create(short _clipStart, short _clipCount, float _clipSpeed, bool _loop)
{
    m_clipStart = _clipStart;
    m_clipCount = _clipCount;
    m_clipSpeed = _clipSpeed;
    m_loop = _loop;

    m_clipCurrent = (float)_clipStart;
    m_clipEnd = (short)(m_clipStart + m_clipCount);
    m_finished = false;
}

void SpriteAnim::ClearMemory()
{
    m_clipStart = 0;
    m_clipCount = 0;
    m_clipEnd = 0;

    m_clipCurrent = 0.0f;
    m_clipSpeed = 0.0f;

    m_loop = true;
    m_finished = false;
}

void SpriteAnim::Restart()
{
    m_clipCurrent = (float)m_clipStart;
    m_finished = false;
}

void SpriteAnim::Update(float _deltaTime)
{
    if (m_clipCount <= 0) return;
    if (m_finished && !m_loop) return;

    m_clipCurrent += m_clipSpeed * _deltaTime;

    if (m_clipCurrent >= m_clipEnd)
    {
        if (m_loop)
        {
            m_clipCurrent = (float)m_clipStart;
        }
        else
        {
           
            m_clipCurrent = (float)(m_clipEnd - 1);
            m_finished = true;
        }
    }
}

void SpriteAnim::Serialize(std::ostream& _stream)
{
    _stream.write(reinterpret_cast<char*>(&m_clipStart), sizeof(m_clipStart));
    _stream.write(reinterpret_cast<char*>(&m_clipCount), sizeof(m_clipCount));
    _stream.write(reinterpret_cast<char*>(&m_clipSpeed), sizeof(m_clipSpeed));
    _stream.write(reinterpret_cast<char*>(&m_loop), sizeof(m_loop));

    Resource::Serialize(_stream);
}

void SpriteAnim::Deserialize(std::istream& _stream)
{
    _stream.read(reinterpret_cast<char*>(&m_clipStart), sizeof(m_clipStart));
    _stream.read(reinterpret_cast<char*>(&m_clipCount), sizeof(m_clipCount));
    _stream.read(reinterpret_cast<char*>(&m_clipSpeed), sizeof(m_clipSpeed));
    _stream.read(reinterpret_cast<char*>(&m_loop), sizeof(m_loop));

    m_clipEnd = (short)(m_clipStart + m_clipCount);
    m_clipCurrent = (float)m_clipStart;
    m_finished = false;

    Resource::Deserialize(_stream);
}

void SpriteAnim::ToString()
{
    cout << "SPRITE ANIMATION: " << endl;
    cout << " Clip Start: " << m_clipStart;
    cout << " Clip Count: " << m_clipCount << endl;
    Resource::ToString();
}
