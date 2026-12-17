#define main original_main
#include "src/main.c"
#undef main
#include "src/mapping.c"
#include <assert.h>
static void tap_key(int b){press(b);release(b);}
int main(){
SDL_Init(SDL_INIT_TIMER);
static Track t={.bpm=120,.rate=48000,.analysed=1,.frames_ready=4800000,.total_frames=4800000,.decode_state=1};
snprintf(g_data,sizeof g_data,"../run/r4test");
load_settings();mapping_defaults();assert(map_single && g_set.single==2 && g_set.sharing==1);
assert(g_set.text_size==2);for(int i=0;i<3;i++){layout_row_change(12,1);settings_save();load_settings();assert(g_set.text_size==i);screen_pick(640,480);assert(SCREEN_H==600-i*60);}
for(int k=0;k<2;k++){
g_set.role=k;
Deck*d=&g_eng.deck[0]; d->track=&t;d->range=.16; d->loop_beats=4; d->pos=48000;d->tempo=0;
press(B_UP);assert(fabs(deck_bpm(d)-120.1)<1e-6);
fine_tick(fine_since+499);assert(fabs(deck_bpm(d)-120.1)<1e-6);
fine_tick(fine_since+500);fine_tick(fine_since+1500);fine_tick(fine_since+1580);fine_tick(fine_since+3000);fine_tick(fine_since+3040);
release(B_UP);assert(fabs(deck_bpm(d)-120.6)<1e-6);tap_key(B_DOWN);assert(fabs(deck_bpm(d)-120.5)<1e-6);
tap_key(B_Y);assert(d->loop_on);tap_key(B_L2);assert(d->loop_beats==2);tap_key(B_R2);assert(d->loop_beats==4);tap_key(B_Y);assert(!d->loop_on);
tap_key(B_L1);assert(d->manual_in);d->pos+=96000;tap_key(B_R1);assert(d->loop_on);tap_key(B_Y);
tap_key(B_START);assert(g_ui.browser);tap_key(B_B);assert(!g_ui.browser);
assert(!g_eng.deck[1].tempo && !g_eng.deck[1].loop_on);
press(B_UP);cancel_holds();assert(!g_held[B_UP] && fine_button==-1);press(B_START);press(B_SELECT);assert(live_exit);cancel_holds();assert(!live_exit && !g_held[B_START] && !g_held[B_SELECT]);

t.bpm=135.003;d->tempo=0;
press(B_SELECT);for(int j=0;j<8;j++)tap_key(B_R2);
assert(fabs(deck_bpm(d)-135.08)<1.e-7);tap_key(B_L2);release(B_SELECT);
assert(fabs(deck_bpm(d)-135.07)<1.e-7);
d->playing=1;press(B_SELECT);press(B_START);assert(!live_exit);cancel_holds();d->playing=0;
unsigned char p[51]={1};s2_event(p,15,k);p[13-k]=16;s2_event(p,15,k);assert(d->playing);
p[13-k]=0;s2_event(p,15,k);p[13-k]=16;s2_event(p,15,k);assert(!d->playing);
p[0]=2;d->volume=.5;s2_event(p,51,k);p[44+2*k]=12;s2_event(p,51,k);assert(d->volume>.7 && d->volume<.8);
t.bpm=120;
layout_row_change(14,1);int pal=g_set.palette;layout_row_change(15,1);settings_save();load_settings();assert(!g_set.dj_lock && g_set.palette==pal);layout_row_change(15,1);
printf("Role %d passed\n",k);}
}
