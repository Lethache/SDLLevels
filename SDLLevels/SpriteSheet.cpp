#include "SpriteSheet.h"
#include <iostream>
#include "ObjectPool.h"

using namespace std;

ObjectPool<SpriteSheet>* SpriteSheet::Pool = nullptr;

SpriteSheet::SpriteSheet()
{
    m_rows = 0;
    m_columns = 0;
    m_clipSizeX = 0;
    m_clipSizeY = 0;
}

SpriteSheet::~SpriteSheet()
{
    for (auto& kv : m_animations)
    {
        if (kv.second)
            SpriteAnim::Pool->ReleaseResource(kv.second);
    }
    m_animations.clear();
}

void SpriteSheet::SetSize(Byte1 _rows, Byte1 _columns, Byte1 _clipSizeX, Byte1 _clipSizeY)
{
    m_rows = _rows;
    m_columns = _columns;
    m_clipSizeX = _clipSizeX;
    m_clipSizeY = _clipSizeY;
}

void SpriteSheet::AddAnimation(AnimationNames _name, short _clipStart, short _clipCount, float _clipSpeed, bool _loop)
{
    SpriteAnim* anim = SpriteAnim::Pool->GetResource();
    anim->Create(_clipStart, _clipCount, _clipSpeed, _loop);
    m_animations[_name] = anim;
}

SDL_FRect SpriteSheet::Update(AnimationNames _name, float _deltaTime)
{
    auto it = m_animations.find(_name);
    if (it == m_animations.end() || it->second == nullptr)
        return SDL_FRect{ 0.f, 0.f, 0.f, 0.f };

    SpriteAnim* anim = it->second;

    short s = anim->GetClipCurrent();
    short posX = (short)((s % m_columns) * m_clipSizeX);
    short posY = (short)((s / m_columns) * m_clipSizeY);

    SDL_FRect r{ (float)posX, (float)posY, (float)m_clipSizeX, (float)m_clipSizeY };

    anim->Update(_deltaTime);
    return r;
}

int SpriteSheet::GetCurrentClip(AnimationNames _name)
{
    auto it = m_animations.find(_name);
    if (it == m_animations.end() || it->second == nullptr) return 0;
    return it->second->GetClipCurrent();
}

void SpriteSheet::RestartAnim(AnimationNames _name)
{
    auto it = m_animations.find(_name);
    if (it == m_animations.end() || !it->second) return;
    it->second->Restart();
}

bool SpriteSheet::IsAnimFinished(AnimationNames _name) const
{
    auto it = m_animations.find(_name);
    if (it == m_animations.end() || !it->second) return true;
    return it->second->IsFinished();
}

void SpriteSheet::Serialize(std::ostream& _stream)
{
    _stream.write(reinterpret_cast<char*>(&m_rows), sizeof(m_rows));
    _stream.write(reinterpret_cast<char*>(&m_columns), sizeof(m_columns));
    _stream.write(reinterpret_cast<char*>(&m_clipSizeX), sizeof(m_clipSizeX));
    _stream.write(reinterpret_cast<char*>(&m_clipSizeY), sizeof(m_clipSizeY));

    int count = (int)m_animations.size();
    _stream.write(reinterpret_cast<char*>(&count), sizeof(count));

    for (auto a : m_animations)
    {
        AnimationNames index = a.first;
        _stream.write(reinterpret_cast<char*>(&index), sizeof(index));
        a.second->Serialize(_stream);
    }

    Texture::Serialize(_stream);
}

void SpriteSheet::Deserialize(std::istream& _stream)
{
    for (auto& kv : m_animations)
    {
        if (kv.second)
            SpriteAnim::Pool->ReleaseResource(kv.second);
    }
    m_animations.clear();

    _stream.read(reinterpret_cast<char*>(&m_rows), sizeof(m_rows));
    _stream.read(reinterpret_cast<char*>(&m_columns), sizeof(m_columns));
    _stream.read(reinterpret_cast<char*>(&m_clipSizeX), sizeof(m_clipSizeX));
    _stream.read(reinterpret_cast<char*>(&m_clipSizeY), sizeof(m_clipSizeY));

    int count;
    _stream.read(reinterpret_cast<char*>(&count), sizeof(count));

    for (int c = 0; c < count; ++c)
    {
        AnimationNames index;
        _stream.read(reinterpret_cast<char*>(&index), sizeof(index));
        SpriteAnim* anim = SpriteAnim::Pool->GetResource();
        anim->Deserialize(_stream);
        m_animations[index] = anim;
    }

    Texture::Deserialize(_stream);
}

void SpriteSheet::ToString()
{
    cout << "SPRITE SHEET: " << endl;
    cout << " Rows: " << (int)m_rows;
    cout << " Columns: " << (int)m_columns;
    cout << " ClipSizeX: " << (int)m_clipSizeX;
    cout << " ClipSizeY: " << (int)m_clipSizeY << endl;

    Resource::ToString();
}
