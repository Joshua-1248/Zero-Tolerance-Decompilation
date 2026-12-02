#include "native_highres_layers_r163.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#define W 8u
#define H 6u
static uint32_t world[W*H], sprite[3*3];
static double depth[W*H];
static ZTR162WallColumn col[W];
int main(void) {
    ZTR163SpriteStats stat;
    memset(world,0,sizeof world);
    memset(col,0,sizeof col);
    /* Wall at z=5 across x 3..4, y 1..4. At y=2, x=4 there is a
       see-through wall texel (palette 0). Other pixels are opaque. */
    for(unsigned x=3;x<=4;x++) {
        col[x].hit=1;col[x].distance=5.0;col[x].first=1;col[x].last=5;
        for(unsigned y=1;y<5;y++)world[y*W+x]=0xff110022u;
    }
    world[2*W+4]=0;
    assert(zt_r163_depth_from_walls(world,W*H,W,W,H,col,W,depth,W*H,W)==0);
    assert(depth[2*W+3]==5.0);
    assert(isinf(depth[2*W+4]));
    assert(isinf(depth[0]));
    for(unsigned i=0;i<9;i++)sprite[i]=0xff009955u;
    sprite[0]=0; /* transparent top left */
    /* Far sprite: wall masks 2 of its pixels, but a transparent hole
       permits the correct original background transparency behavior. */
    assert(zt_r163_sprite_composite(world,W*H,W,W,H,depth,W*H,W,
        sprite,9,3,3,3,2,2,8.0,&stat)==0);
    assert(stat.considered==9&&stat.transparent==1&&stat.hidden_by_depth==5);
    assert(world[2*W+3]==0xff110022u);
    assert(world[2*W+4]==0xff009955u);
    assert(depth[2*W+4]==8.0);
    /* A nearer sprite draws above both the far sprite and the wall,
       independently of call ordering. */
    for(unsigned i=0;i<9;i++)sprite[i]=0xffcc0000u;
    assert(zt_r163_sprite_composite(world,W*H,W,W,H,depth,W*H,W,
        sprite,9,3,3,3,2,2,3.0,&stat)==0);
    assert(stat.drawn==9 && stat.hidden_by_depth==0);
    assert(world[2*W+3]==0xffcc0000u);
    assert(depth[2*W+3]==3.0);
    assert(zt_r163_sprite_composite(world,W*H,W,W,H,depth,W*H,W,
        sprite,9,3,3,3,2,2,4.0,&stat)==0);
    assert(stat.drawn==0 && stat.hidden_by_depth==9);
    /* Negative coordinates clip without signed underflow or OOB writes. */
    assert(zt_r163_sprite_composite(world,W*H,W,W,H,depth,W*H,W,
        sprite,9,3,3,3,-2,-2,1.0,&stat)==0);
    assert(stat.drawn==1&&stat.clipped==8);
    /* Invalid buffers & nonfinite depths never touch the framebuffer. */
    assert(zt_r163_sprite_composite(world,W*H-1,W,W,H,depth,W*H,W,
        sprite,9,3,3,3,0,0,2.0,NULL)==-1);
    assert(zt_r163_sprite_composite(world,W*H,W,W,H,depth,W*H,W,
        sprite,9,3,3,3,0,0,NAN,NULL)==-1);
    col[4].distance=NAN;
    depth[0]=42.0;
    assert(zt_r163_depth_from_walls(world,W*H,W,W,H,col,W,depth,W*H,W)==-2);
    assert(depth[0]==42.0);
    col[4].distance=5.0;
    assert(zt_r163_depth_from_walls(world,W*H,W,W,H,col,W-1,depth,W*H,W)==-1);
    puts("PASS R163 pixel depth, wall occlusion, transparent texels, sprite layers, clipping, validation");
    return 0;
}
