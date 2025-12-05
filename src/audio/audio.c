/*
 * audio.c
 * Implémentation du gestionnaire audio avec afplay (compatible macOS)
 */

#include "audio/audio.h"
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <string.h>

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
    } else if (pid > 0) {
        // Nettoyer les processus zombies sans bloquer
        waitpid(-1, NULL, WNOHANG);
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
    manager->musicPid = -1;  // Pas de musique en cours au démarrage
    manager->flagFile[0] = '\0';  // Pas de fichier flag au démarrage
    
    // Les chemins sont maintenant de simples chaînes
    manager->shootBuffer = NULL;
    manager->explosionBuffer = NULL;
    manager->hitBuffer = NULL;
    manager->shootSound = NULL;
    manager->explosionSound = NULL;
    manager->hitSound = NULL;
    
    return manager;
}

/*
 * Détruit le gestionnaire audio
 */
void audio_manager_destroy(AudioManager* manager)
{
    if (manager) {
        // Arrêter la musique si elle est en cours
        audio_manager_stop_boss_music(manager);
        
        free(manager);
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
    }
}

/*
 * Lance la musique de boss en boucle
 */
void audio_manager_play_boss_music(AudioManager* manager, int bossType)
{
    if (!manager || !manager->enabled) {
        return;
    }
    
    // Arrêter la musique précédente si elle existe
    audio_manager_stop_boss_music(manager);
    
    // Choisir le script selon le type de boss
    const char* musicScript;
    if (bossType == 1) {  // BOSS_TYPE_PAIN
        musicScript = "assets/music/play_pain_music.sh";
    } else if (bossType == 2) {  // BOSS_TYPE_ADMIRALS
        musicScript = "assets/music/play_admirals_music.sh";
    } else {  // BOSS_TYPE_CELL ou défaut
        musicScript = "assets/music/play_boss_music.sh";
    }
    
    // Fork pour jouer la musique en arrière-plan avec boucle
    pid_t pid = fork();
    
    if (pid == 0) {
        // Processus enfant : jouer la musique en boucle
        freopen("/dev/null", "w", stdout);
        freopen("/dev/null", "w", stderr);
        
        // Créer un nouveau groupe de processus pour pouvoir tuer tous les enfants
        setpgid(0, 0);
        
        // Lancer le script qui gère la boucle avec fichier flag
        execlp("sh", "sh", "-c", musicScript, NULL);
        
        // Si execlp échoue
        exit(1);
    } else if (pid > 0) {
        // Processus parent : construire le chemin du fichier flag
        snprintf(manager->flagFile, sizeof(manager->flagFile), "/tmp/boss_music_%d.flag", pid);
        manager->musicPid = pid;
        printf("🎵 Musique de boss lancée (PID: %d, Flag: %s, Type: %d)\n", pid, manager->flagFile, bossType);
    }
}

/*
 * Arrête la musique de boss
 */
void audio_manager_stop_boss_music(AudioManager* manager)
{
    if (!manager || manager->musicPid <= 0) {
        return;
    }
    
    printf("🎵 Arrêt de la musique de boss (PID: %d)...\n", manager->musicPid);
    
    // Supprimer le fichier flag pour signaler au script de s'arrêter
    if (manager->flagFile[0] != '\0') {
        unlink(manager->flagFile);
        printf("🎵 Fichier flag supprimé: %s\n", manager->flagFile);
    }
    
    // Attendre un peu que le script détecte la suppression du flag
    usleep(100000);  // 100ms
    
    // Tuer le groupe de processus pour être certain
    killpg(getpgid(manager->musicPid), SIGKILL);
    
    // Forcer l'arrêt de tous les afplay restants
    system("killall -9 afplay 2>/dev/null");
    
    // Nettoyer le processus zombie
    waitpid(manager->musicPid, NULL, WNOHANG);
    
    printf("🎵 Musique de boss arrêtée\n");
    manager->musicPid = -1;
    manager->flagFile[0] = '\0';
}
