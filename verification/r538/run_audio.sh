#!/bin/bash
set -eu
cd "$(dirname "$0")/../.."
: "${BZT_3M:?}"
cc=${1:-gcc}
for test in test_r538_bzt_audio test_r513_beyond_options; do
 "$cc" -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc/original_c -Isrc tests/$test.c src/bzt/bzt_{renderer_setup,render_leaves,native,map,startup,sound_init,sound_dispatch,frontend_graphics,frontend_menu,frontend_runtime,audio}.c src/original_c/screen_scale_entry_r62.c src/{native_original_counter_1e00e,native_menu_vdp,rom_discovery,native_audio_r164,native_sound_chips_r164}.c src/original_c/{boot_stage2,controller_r3,vdp_command_queue_r40}.c build/${cc}_native_z80_r164_gen.o -lcrypto -pthread -ldl -lm build/${cc}_native_view_r158_gen.o -o build/${test}_$cc
 stdbuf -oL build/${test}_$cc "$BZT_3M"
done
"$cc" -O2 -std=c11 -Wall -Wextra -Werror -pedantic -Isrc/original_c -Isrc tests/test_r508_beyond_frontend.c src/bzt/bzt_{native,map,startup,sound_init,sound_dispatch,frontend_graphics}.c src/{native_menu_vdp,rom_discovery}.c src/original_c/{boot_stage2,controller_r3}.c -lcrypto -o build/test_r538_bzt_packets_$cc
stdbuf -oL build/test_r538_bzt_packets_$cc "$BZT_3M"
bash verification/r537/run_cold.sh "$cc"
