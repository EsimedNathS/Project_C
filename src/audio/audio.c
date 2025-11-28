/*
 * audio.c
 * Implémentation du gestionnaire audio avec afplay (compatible macOS)
 */

#include "audio/audio.h"
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>

/*
 * Joue un son en utilisant afplay (utilitaire macOS)
 */
static void play_sound_file(const char* filename)
{
    // Fork pour jouer le son en arrière-plan sans bloquer le jeu
    pid_t pid = fork();
    
    if (pid == 0) {
        // Processus enfant : jouer le son
        // Rediriger stdout et stderr vers /dev/null pour éviter les messages
        freopen("/dev/null", "w", stdout);
        freopen("/dev/null", "w", stderr);
        
        // Exécuter afplay
        execlp("afplay", "afplay", filename, NULL);
        
        // Si on arrive ici, execlp a échoué
        exit(1);
    }
    // Processus parent : continuer le jeu normalement
}

/*
 * Crée le gestionnaire audio
 */
AudioManager* audio_manager_create(void)
{
    AudioManager* manager = (AudioManager*)malloc(sizeof(AudioManager));
    if (!manager) {
        printf("Erreur : Impossible d'allouer la mémoire pour le gestionnaire audio\n");
        return NULL;
    }
    
    manager->enabled = true;
    
    // Les chemins sont maintenant de simples chaînes
    manager->shootBuffer = NULL;
    manager->explosionBuffer = NULL;
    manager->hitBuffer = NULL;
    manager->shootSound = NULL;
    manager->explosionSound = NULL;
    manager->hitSound = NULL;
    
    printf("Gestionnaire audio créé (utilise afplay macOS)\n");
    return manager;
}

/*
 * Détruit le gestionnaire audio
 */
void audio_manager_destroy(AudioManager* manager)
{
    if (manager) {
        free(manager);
        printf("Gestionnaire audio détruit\n");
    }
}

/*
 * Joue le son de tir
 */
void audio_manager_play_shoot(AudioManager* manager)
{
    if (manager && manager->enabled) {
        play_sound_file("sounds/shoot.aiff");
    }
}

/*
 * Joue le son d'explosion
 */
void audio_manager_play_explosion(AudioManager* manager)
{
    if (manager && manager->enabled) {
        play_sound_file("sounds/explosion.aiff");
    }
}

/*
 * Joue le son de coup reçu
 */
void audio_manager_play_hit(AudioManager* manager)
{
    if (manager && manager->enabled) {
        play_sound_file("sounds/hit.aiff");
    }
}

/*
 * Active/désactive les sons
 */
void audio_manager_set_enabled(AudioManager* manager, bool enabled)
{
    if (manager) {
        manager->enabled = enabled;
        printf("Sons %s\n", enabled ? "activés" : "désactivés");
    }
}
