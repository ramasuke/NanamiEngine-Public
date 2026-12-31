#include "UiSoundBank.h"

#include <algorithm>

namespace GamePlay::Sound
{
    void UiSoundBank::Play(const FIELD(NanamiEngine::Module::Asset::UiSoundBankData)& bank, const UiSe se, const int volume)
    {
        const auto data = bank.get();
        if (!data)
            return;

        if (const auto field = data->Find(se))
            Play(field->get(), volume);
    }

    void UiSoundBank::Play(const FIELD(NanamiEngine::Module::Asset::UiSoundBankData)& bank, const FIELD(NanamiEngine::Module::Asset::SoundFile)& overrideSound, const UiSe fallback)
    {
        if (const auto sound = overrideSound.get())
        {
            Play(sound);
            return;
        }
        Play(bank, fallback);
    }

    void UiSoundBank::Play(const std::shared_ptr<NanamiEngine::Module::Asset::SoundFile>& sound, const int volume)
    {
        if (!sound)
            return;

        const NanamiEngine::Platform::SoundHandle handle = sound->GetDxLibHandle();
        if (!handle.IsValid())
            return;

        if (volume >= 0)
            sound->SetNextPlayVolume(std::clamp(volume, 0, 255));
        sound->Play(false, true);
    }
}
