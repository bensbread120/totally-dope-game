#pragma once
#include <array>
#include <string>
#include <map>
#include <SDL3/SDL.h>

enum class Music {
	BensBackingTrack
};

enum class Effect {
	AdvEnemtSpawn,
	Explosion,
	Hit,
	HomingMissile,
	LaserShoot,
	Lazer,
	Missile,
	Movement,
	Movement2,
	Movement3,
	PlasmaShot,
	SwordAttackSlightCrunch1,
	SwordAttackSlightCrunch2,
	SwordAttackSlightCrunch3,
	SwordAttackSlightCrunch4,
	SwordAttackSlightCrunch5
};

struct Sound
{
	SDL_AudioStream* audiostream = nullptr;
	Uint8* wavData = nullptr;
	Uint32 wavDataLen = 0;
	Uint8 startFrame = 0;
};


class SoundCatalogue {
private:
	Sound loadSound(std::string path);

public:
	std::map<Music, Sound> music;
	std::map<Effect, Sound> effects;
	
	void loadSoundCatalogue();
	void playEffect(Effect effect);
	void playMusic(Music music);

	// Plays a Sound you already hold a copy of (e.g. one stored on an
	// Animation). static, so it doesn't need a catalogue to call it.
	static void playSound(const Sound& sound);
};