/*
 * Runs a Render translator's GIF data, and so its draws, on a second thread.
 * The order of everything the translator does stays the same. A vsync waits for
 * the thread; call gs_thread_sync() before anything else touches the translator
 * or its backend.
 */
#ifndef SOTC_PORT_PLATFORM_SDL_GS_THREAD_H
#define SOTC_PORT_PLATFORM_SDL_GS_THREAD_H

struct gs_translator;

/* One translator at a time. Returns 0, or -1 (SDL_GetError says why). */
int gs_thread_start(struct gs_translator *t);
/* Waits until the thread has run everything fed to the translator. */
void gs_thread_sync(void);
/* Syncs, ends the thread and detaches the translator. */
void gs_thread_stop(void);

#endif
