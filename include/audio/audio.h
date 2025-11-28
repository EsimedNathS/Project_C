/*
 * audio.h
 * Gestionnaire audio simplifié pour macOS (utilise afplay)
 */

#ifndef AUDIO_H
#define AUDIO_H

#include <stdbool.h>

// Gestionnaire audio
typedef struct {
    bool enabled;
    
    // Plus besoin des structures SFML, juste des placeholders
    void* shootBuffer;
    void* explosionBuffer;
    void* hitBuffer;
    void* shootSound;
    void* explosionSound;
    void* hitSound;
} AudioManager;

// Fonctions audio
AudioManager* audio_manager_create(void);
void audio_manager_destroy(AudioManager* manager);
void audio_manager_play_shoot(AudioManager* manager);
void audio_manager_play_explosion(AudioManager* manager);
void audio_manager_play_hit(AudioManager* manager);
void audio_manager_set_enabled(AudioManager* manager, bool enabled);

#endif // AUDIO_H
