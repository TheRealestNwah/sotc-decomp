#ifndef MANAGER_SEQUENCE_PARTICLE_H
#define MANAGER_SEQUENCE_PARTICLE_H

typedef struct ParticleKickInfo {
    int emitter;
    int particle;
} ParticleKickInfo;
typedef struct {
    int id;
    void *emitter;
} EmitterRef;

unsigned char *SequenceKickParticle(int particle, char *geometry);
int KickParticleGetResourceId(unsigned char *object);

#endif /* MANAGER_SEQUENCE_PARTICLE_H */
