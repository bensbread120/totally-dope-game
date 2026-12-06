#include "sound_catalogue.h"

const std::string audioAssetsBase = "assets/audio/";

const std::map<Music, std::string> musicFiles = {
	{ Music::BensBackingTrack, "BensBackingTrack.wav" }
};

const std::map<Effect, std::string> effectFiles = {
	{ Effect::AdvEnemtSpawn, "AdvEnemtSpawn.wav" },
	{ Effect::Explosion, "Explosion.wav" },
	{ Effect::Hit, "Hit.wav" },
	{ Effect::HomingMissile, "HomingMissile.wav" },
	{ Effect::LaserShoot, "LaserShoot.wav" },
	{ Effect::Lazer, "Lazer.wav" },
	{ Effect::Missile, "Missile.wav" },
	{ Effect::Movement, "Movement.wav" },
	{ Effect::Movement2, "Movement2.wav" },
	{ Effect::Movement3, "Movement3.wav" },
	{ Effect::PlasmaShot, "PlasmaShot.wav" },
	{ Effect::SwordAttackSlightCrunch1, "SwordAttackSlightCrunch1.wav" },
	{ Effect::SwordAttackSlightCrunch2, "SwordAttackSlightCrunch2.wav" },
	{ Effect::SwordAttackSlightCrunch3, "SwordAttackSlightCrunch3.wav" },
	{ Effect::SwordAttackSlightCrunch4, "SwordAttackSlightCrunch4.wav" },
	{ Effect::SwordAttackSlightCrunch5, "SwordAttackSlightCrunch5.wav" }
};

void SoundCatalogue::loadSoundCatalogue() {
	for (const auto& [name, path] : musicFiles) {
		music[name] = loadSound(path);
	}

	for (const auto& [name, path] : effectFiles) {
		effects[name] = loadSound(path);
	}
}

Sound SoundCatalogue::loadSound(std::string path) {
	char* wavPath = nullptr;
	Sound sound = {};
	
	if (SDL_asprintf(&wavPath, "%s%s%s", SDL_GetBasePath(), audioAssetsBase.c_str(), path.c_str()) < 0 || !wavPath) {
		SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Error", "Failed to build audio file path", nullptr);
		return sound;
	}

	SDL_AudioSpec loadedSpec{};
	if (!SDL_LoadWAV(wavPath, &loadedSpec, &sound.wavData, &sound.wavDataLen)) {
		SDL_free(wavPath);
		SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Error", SDL_GetError(), nullptr);
		return sound;
	}
	SDL_free(wavPath);

	sound.audiostream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &loadedSpec, nullptr, nullptr);
	if (!sound.audiostream) {
		SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Error", SDL_GetError(), nullptr);
		return sound;
	}
	SDL_ResumeAudioStreamDevice(sound.audiostream);

	return sound;
}

void SoundCatalogue::playEffect(Effect effect)
{
	playSound(effects[effect]);
}

void SoundCatalogue::playSound(const Sound& sound)
{
	SDL_PutAudioStreamData(sound.audiostream, sound.wavData, (int)sound.wavDataLen);
}

void SoundCatalogue::playMusic(Music music) {
	Sound sound = this->music[music];
	int queued = SDL_GetAudioStreamQueued(sound.audiostream);
	if (queued >= 0 && queued < (int)sound.wavDataLen) {
		SDL_PutAudioStreamData(sound.audiostream, sound.wavData, (int)sound.wavDataLen);
	}
}