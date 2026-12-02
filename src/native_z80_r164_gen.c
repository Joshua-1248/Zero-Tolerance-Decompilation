/* Zero Tolerance (Genesis) original Z80 programs reconstructed as
 * register-level C by tools/z80tc/z80tc.py (R164).  Every block is one
 * original Z80 instruction (address and mnemonic in the comment); the
 * function is re-entrant at instruction boundaries (CHK). */
#include "native_z80_r164.h"
#define BC ((uint16_t)((z->b<<8)|z->c))
#define DE ((uint16_t)((z->d<<8)|z->e))
#define HL ((uint16_t)((z->h<<8)|z->l))
#define AF ((uint16_t)((z->a<<8)|z->f))
/* Instruction boundary: stop at the virtual-time target, or accept the
 * VBlank INT (IM 1 -> RST $38, 13 T) when enabled and asserted. */
#define CHK(pc_) do { if(z->t >= z->until){ z->pc=(pc_); return; } \
    if(z->iff1 && !z->ei_delay && z->t < z->int_until){ z->halted=0; z->iff1=z->iff2=0; \
        zt_z80_push(z,(pc_)); z->t+=13; z->int_until=0; goto L_0038; } z->ei_delay=0; } while(0)

/* ---- original Z80 program "driver": ROM $058F78..$05A803, 2602 instruction addresses ---- */
void zt_z80_run_driver(ZTZ80 *z) {
dispatch:
    switch(z->pc) {
    case 0x0000: goto L_0000;
    case 0x0001: goto L_0001;
    case 0x0003: goto L_0003;
    case 0x0004: goto L_0004;
    case 0x0006: goto L_0006;
    case 0x0007: goto L_0007;
    case 0x0008: goto L_0008;
    case 0x0009: goto L_0009;
    case 0x000A: goto L_000A;
    case 0x000B: goto L_000B;
    case 0x000C: goto L_000C;
    case 0x000D: goto L_000D;
    case 0x000E: goto L_000E;
    case 0x000F: goto L_000F;
    case 0x0010: goto L_0010;
    case 0x0011: goto L_0011;
    case 0x0012: goto L_0012;
    case 0x0013: goto L_0013;
    case 0x0014: goto L_0014;
    case 0x0015: goto L_0015;
    case 0x0016: goto L_0016;
    case 0x0017: goto L_0017;
    case 0x0018: goto L_0018;
    case 0x0019: goto L_0019;
    case 0x001A: goto L_001A;
    case 0x001B: goto L_001B;
    case 0x001C: goto L_001C;
    case 0x001D: goto L_001D;
    case 0x001E: goto L_001E;
    case 0x001F: goto L_001F;
    case 0x0020: goto L_0020;
    case 0x0021: goto L_0021;
    case 0x0022: goto L_0022;
    case 0x0023: goto L_0023;
    case 0x0024: goto L_0024;
    case 0x0025: goto L_0025;
    case 0x0026: goto L_0026;
    case 0x0027: goto L_0027;
    case 0x0028: goto L_0028;
    case 0x0029: goto L_0029;
    case 0x002A: goto L_002A;
    case 0x002B: goto L_002B;
    case 0x002C: goto L_002C;
    case 0x002D: goto L_002D;
    case 0x002E: goto L_002E;
    case 0x002F: goto L_002F;
    case 0x0030: goto L_0030;
    case 0x0031: goto L_0031;
    case 0x0032: goto L_0032;
    case 0x0033: goto L_0033;
    case 0x0034: goto L_0034;
    case 0x0035: goto L_0035;
    case 0x0036: goto L_0036;
    case 0x0037: goto L_0037;
    case 0x0038: goto L_0038;
    case 0x003C: goto L_003C;
    case 0x0041: goto L_0041;
    case 0x0042: goto L_0042;
    case 0x0043: goto L_0043;
    case 0x0044: goto L_0044;
    case 0x0047: goto L_0047;
    case 0x0048: goto L_0048;
    case 0x0049: goto L_0049;
    case 0x004B: goto L_004B;
    case 0x004D: goto L_004D;
    case 0x004E: goto L_004E;
    case 0x004F: goto L_004F;
    case 0x0052: goto L_0052;
    case 0x0053: goto L_0053;
    case 0x0056: goto L_0056;
    case 0x005A: goto L_005A;
    case 0x005B: goto L_005B;
    case 0x005E: goto L_005E;
    case 0x005F: goto L_005F;
    case 0x0062: goto L_0062;
    case 0x0063: goto L_0063;
    case 0x0064: goto L_0064;
    case 0x0065: goto L_0065;
    case 0x0066: goto L_0066;
    case 0x006A: goto L_006A;
    case 0x006D: goto L_006D;
    case 0x006F: goto L_006F;
    case 0x0071: goto L_0071;
    case 0x0074: goto L_0074;
    case 0x0077: goto L_0077;
    case 0x007B: goto L_007B;
    case 0x007D: goto L_007D;
    case 0x007F: goto L_007F;
    case 0x0083: goto L_0083;
    case 0x0087: goto L_0087;
    case 0x008B: goto L_008B;
    case 0x008D: goto L_008D;
    case 0x008E: goto L_008E;
    case 0x0090: goto L_0090;
    case 0x0094: goto L_0094;
    case 0x0098: goto L_0098;
    case 0x009A: goto L_009A;
    case 0x009C: goto L_009C;
    case 0x009F: goto L_009F;
    case 0x00A1: goto L_00A1;
    case 0x00A3: goto L_00A3;
    case 0x00A7: goto L_00A7;
    case 0x00AB: goto L_00AB;
    case 0x00AD: goto L_00AD;
    case 0x00AF: goto L_00AF;
    case 0x00B3: goto L_00B3;
    case 0x00B6: goto L_00B6;
    case 0x00B7: goto L_00B7;
    case 0x00B8: goto L_00B8;
    case 0x00BA: goto L_00BA;
    case 0x00BB: goto L_00BB;
    case 0x00BD: goto L_00BD;
    case 0x00C0: goto L_00C0;
    case 0x00C1: goto L_00C1;
    case 0x00C5: goto L_00C5;
    case 0x00C9: goto L_00C9;
    case 0x00CC: goto L_00CC;
    case 0x00CF: goto L_00CF;
    case 0x00D1: goto L_00D1;
    case 0x00D4: goto L_00D4;
    case 0x00D6: goto L_00D6;
    case 0x00D8: goto L_00D8;
    case 0x00DC: goto L_00DC;
    case 0x00DF: goto L_00DF;
    case 0x00E2: goto L_00E2;
    case 0x00E5: goto L_00E5;
    case 0x00E7: goto L_00E7;
    case 0x00E9: goto L_00E9;
    case 0x00EA: goto L_00EA;
    case 0x00EC: goto L_00EC;
    case 0x00EE: goto L_00EE;
    case 0x00F1: goto L_00F1;
    case 0x00F4: goto L_00F4;
    case 0x00F7: goto L_00F7;
    case 0x00FB: goto L_00FB;
    case 0x00FE: goto L_00FE;
    case 0x0100: goto L_0100;
    case 0x0103: goto L_0103;
    case 0x0107: goto L_0107;
    case 0x010A: goto L_010A;
    case 0x010D: goto L_010D;
    case 0x010E: goto L_010E;
    case 0x0110: goto L_0110;
    case 0x0112: goto L_0112;
    case 0x0115: goto L_0115;
    case 0x0117: goto L_0117;
    case 0x0118: goto L_0118;
    case 0x011A: goto L_011A;
    case 0x011C: goto L_011C;
    case 0x011F: goto L_011F;
    case 0x0121: goto L_0121;
    case 0x0122: goto L_0122;
    case 0x0124: goto L_0124;
    case 0x0127: goto L_0127;
    case 0x0129: goto L_0129;
    case 0x012C: goto L_012C;
    case 0x0130: goto L_0130;
    case 0x0132: goto L_0132;
    case 0x0134: goto L_0134;
    case 0x0136: goto L_0136;
    case 0x013A: goto L_013A;
    case 0x013D: goto L_013D;
    case 0x0140: goto L_0140;
    case 0x0142: goto L_0142;
    case 0x0145: goto L_0145;
    case 0x0147: goto L_0147;
    case 0x014B: goto L_014B;
    case 0x014F: goto L_014F;
    case 0x0151: goto L_0151;
    case 0x0152: goto L_0152;
    case 0x0154: goto L_0154;
    case 0x0158: goto L_0158;
    case 0x015C: goto L_015C;
    case 0x015E: goto L_015E;
    case 0x0160: goto L_0160;
    case 0x0161: goto L_0161;
    case 0x0162: goto L_0162;
    case 0x0163: goto L_0163;
    case 0x0166: goto L_0166;
    case 0x0169: goto L_0169;
    case 0x016D: goto L_016D;
    case 0x0171: goto L_0171;
    case 0x0173: goto L_0173;
    case 0x0177: goto L_0177;
    case 0x017A: goto L_017A;
    case 0x017C: goto L_017C;
    case 0x017E: goto L_017E;
    case 0x0180: goto L_0180;
    case 0x0182: goto L_0182;
    case 0x0184: goto L_0184;
    case 0x0185: goto L_0185;
    case 0x0189: goto L_0189;
    case 0x018B: goto L_018B;
    case 0x018F: goto L_018F;
    case 0x0192: goto L_0192;
    case 0x0194: goto L_0194;
    case 0x0196: goto L_0196;
    case 0x0198: goto L_0198;
    case 0x019A: goto L_019A;
    case 0x019C: goto L_019C;
    case 0x019D: goto L_019D;
    case 0x01A1: goto L_01A1;
    case 0x01A3: goto L_01A3;
    case 0x01A7: goto L_01A7;
    case 0x01AA: goto L_01AA;
    case 0x01AC: goto L_01AC;
    case 0x01AE: goto L_01AE;
    case 0x01B0: goto L_01B0;
    case 0x01B2: goto L_01B2;
    case 0x01B4: goto L_01B4;
    case 0x01B5: goto L_01B5;
    case 0x01B9: goto L_01B9;
    case 0x01BB: goto L_01BB;
    case 0x01BF: goto L_01BF;
    case 0x01C2: goto L_01C2;
    case 0x01C4: goto L_01C4;
    case 0x01C6: goto L_01C6;
    case 0x01C8: goto L_01C8;
    case 0x01CA: goto L_01CA;
    case 0x01CC: goto L_01CC;
    case 0x01CD: goto L_01CD;
    case 0x01D0: goto L_01D0;
    case 0x01D1: goto L_01D1;
    case 0x01D2: goto L_01D2;
    case 0x01D3: goto L_01D3;
    case 0x01D6: goto L_01D6;
    case 0x01D9: goto L_01D9;
    case 0x01DC: goto L_01DC;
    case 0x01DD: goto L_01DD;
    case 0x01E0: goto L_01E0;
    case 0x01E1: goto L_01E1;
    case 0x01E3: goto L_01E3;
    case 0x01E5: goto L_01E5;
    case 0x01E6: goto L_01E6;
    case 0x01E9: goto L_01E9;
    case 0x01EC: goto L_01EC;
    case 0x01ED: goto L_01ED;
    case 0x01EE: goto L_01EE;
    case 0x01F0: goto L_01F0;
    case 0x01F3: goto L_01F3;
    case 0x01F4: goto L_01F4;
    case 0x01F5: goto L_01F5;
    case 0x01F6: goto L_01F6;
    case 0x01F9: goto L_01F9;
    case 0x01FC: goto L_01FC;
    case 0x01FE: goto L_01FE;
    case 0x0202: goto L_0202;
    case 0x0205: goto L_0205;
    case 0x0207: goto L_0207;
    case 0x0209: goto L_0209;
    case 0x020A: goto L_020A;
    case 0x020B: goto L_020B;
    case 0x020D: goto L_020D;
    case 0x020F: goto L_020F;
    case 0x0212: goto L_0212;
    case 0x0213: goto L_0213;
    case 0x0214: goto L_0214;
    case 0x0217: goto L_0217;
    case 0x0219: goto L_0219;
    case 0x021A: goto L_021A;
    case 0x021B: goto L_021B;
    case 0x021C: goto L_021C;
    case 0x021D: goto L_021D;
    case 0x021E: goto L_021E;
    case 0x021F: goto L_021F;
    case 0x0220: goto L_0220;
    case 0x0223: goto L_0223;
    case 0x0226: goto L_0226;
    case 0x0227: goto L_0227;
    case 0x0228: goto L_0228;
    case 0x0229: goto L_0229;
    case 0x022A: goto L_022A;
    case 0x022D: goto L_022D;
    case 0x022F: goto L_022F;
    case 0x0231: goto L_0231;
    case 0x0232: goto L_0232;
    case 0x0234: goto L_0234;
    case 0x0236: goto L_0236;
    case 0x0237: goto L_0237;
    case 0x023A: goto L_023A;
    case 0x023C: goto L_023C;
    case 0x023D: goto L_023D;
    case 0x0240: goto L_0240;
    case 0x0241: goto L_0241;
    case 0x0244: goto L_0244;
    case 0x0245: goto L_0245;
    case 0x0247: goto L_0247;
    case 0x0248: goto L_0248;
    case 0x0249: goto L_0249;
    case 0x024A: goto L_024A;
    case 0x024B: goto L_024B;
    case 0x024C: goto L_024C;
    case 0x024D: goto L_024D;
    case 0x024E: goto L_024E;
    case 0x024F: goto L_024F;
    case 0x0250: goto L_0250;
    case 0x0251: goto L_0251;
    case 0x0252: goto L_0252;
    case 0x0253: goto L_0253;
    case 0x0254: goto L_0254;
    case 0x0255: goto L_0255;
    case 0x0256: goto L_0256;
    case 0x0257: goto L_0257;
    case 0x0258: goto L_0258;
    case 0x0259: goto L_0259;
    case 0x025B: goto L_025B;
    case 0x025C: goto L_025C;
    case 0x025E: goto L_025E;
    case 0x0261: goto L_0261;
    case 0x0265: goto L_0265;
    case 0x0267: goto L_0267;
    case 0x0269: goto L_0269;
    case 0x026B: goto L_026B;
    case 0x026F: goto L_026F;
    case 0x0271: goto L_0271;
    case 0x0273: goto L_0273;
    case 0x0276: goto L_0276;
    case 0x0278: goto L_0278;
    case 0x027A: goto L_027A;
    case 0x027C: goto L_027C;
    case 0x027D: goto L_027D;
    case 0x0281: goto L_0281;
    case 0x0283: goto L_0283;
    case 0x0285: goto L_0285;
    case 0x0288: goto L_0288;
    case 0x028C: goto L_028C;
    case 0x028D: goto L_028D;
    case 0x0291: goto L_0291;
    case 0x0294: goto L_0294;
    case 0x0298: goto L_0298;
    case 0x029A: goto L_029A;
    case 0x029E: goto L_029E;
    case 0x02A0: goto L_02A0;
    case 0x02A4: goto L_02A4;
    case 0x02A7: goto L_02A7;
    case 0x02AB: goto L_02AB;
    case 0x02AD: goto L_02AD;
    case 0x02B1: goto L_02B1;
    case 0x02B7: goto L_02B7;
    case 0x02B8: goto L_02B8;
    case 0x02B9: goto L_02B9;
    case 0x02BA: goto L_02BA;
    case 0x02BB: goto L_02BB;
    case 0x02BD: goto L_02BD;
    case 0x02C0: goto L_02C0;
    case 0x02C1: goto L_02C1;
    case 0x02C2: goto L_02C2;
    case 0x02C3: goto L_02C3;
    case 0x02C4: goto L_02C4;
    case 0x02C5: goto L_02C5;
    case 0x02C6: goto L_02C6;
    case 0x02C7: goto L_02C7;
    case 0x02C8: goto L_02C8;
    case 0x02CA: goto L_02CA;
    case 0x02CB: goto L_02CB;
    case 0x02CC: goto L_02CC;
    case 0x02CD: goto L_02CD;
    case 0x02CE: goto L_02CE;
    case 0x02CF: goto L_02CF;
    case 0x02D0: goto L_02D0;
    case 0x02D1: goto L_02D1;
    case 0x02D4: goto L_02D4;
    case 0x02D7: goto L_02D7;
    case 0x02DA: goto L_02DA;
    case 0x02DD: goto L_02DD;
    case 0x02DE: goto L_02DE;
    case 0x02DF: goto L_02DF;
    case 0x02E0: goto L_02E0;
    case 0x02E2: goto L_02E2;
    case 0x02E5: goto L_02E5;
    case 0x02E7: goto L_02E7;
    case 0x02EA: goto L_02EA;
    case 0x02EB: goto L_02EB;
    case 0x02EC: goto L_02EC;
    case 0x02EE: goto L_02EE;
    case 0x02F0: goto L_02F0;
    case 0x02F1: goto L_02F1;
    case 0x02F2: goto L_02F2;
    case 0x02F3: goto L_02F3;
    case 0x02F4: goto L_02F4;
    case 0x02F6: goto L_02F6;
    case 0x02F8: goto L_02F8;
    case 0x02F9: goto L_02F9;
    case 0x0302: goto L_0302;
    case 0x0303: goto L_0303;
    case 0x0304: goto L_0304;
    case 0x0307: goto L_0307;
    case 0x0308: goto L_0308;
    case 0x0309: goto L_0309;
    case 0x030A: goto L_030A;
    case 0x030C: goto L_030C;
    case 0x030E: goto L_030E;
    case 0x030F: goto L_030F;
    case 0x0310: goto L_0310;
    case 0x0313: goto L_0313;
    case 0x0314: goto L_0314;
    case 0x0317: goto L_0317;
    case 0x0318: goto L_0318;
    case 0x0319: goto L_0319;
    case 0x031A: goto L_031A;
    case 0x031D: goto L_031D;
    case 0x031F: goto L_031F;
    case 0x0322: goto L_0322;
    case 0x0325: goto L_0325;
    case 0x0328: goto L_0328;
    case 0x0329: goto L_0329;
    case 0x032A: goto L_032A;
    case 0x032C: goto L_032C;
    case 0x032E: goto L_032E;
    case 0x0330: goto L_0330;
    case 0x0333: goto L_0333;
    case 0x0335: goto L_0335;
    case 0x0338: goto L_0338;
    case 0x0339: goto L_0339;
    case 0x033B: goto L_033B;
    case 0x033E: goto L_033E;
    case 0x0341: goto L_0341;
    case 0x0344: goto L_0344;
    case 0x0347: goto L_0347;
    case 0x034A: goto L_034A;
    case 0x034D: goto L_034D;
    case 0x0350: goto L_0350;
    case 0x0351: goto L_0351;
    case 0x0353: goto L_0353;
    case 0x0356: goto L_0356;
    case 0x0359: goto L_0359;
    case 0x035C: goto L_035C;
    case 0x035D: goto L_035D;
    case 0x035F: goto L_035F;
    case 0x0360: goto L_0360;
    case 0x0362: goto L_0362;
    case 0x0363: goto L_0363;
    case 0x0365: goto L_0365;
    case 0x0368: goto L_0368;
    case 0x0369: goto L_0369;
    case 0x036B: goto L_036B;
    case 0x036E: goto L_036E;
    case 0x0371: goto L_0371;
    case 0x0374: goto L_0374;
    case 0x0377: goto L_0377;
    case 0x0378: goto L_0378;
    case 0x037B: goto L_037B;
    case 0x037D: goto L_037D;
    case 0x0380: goto L_0380;
    case 0x0383: goto L_0383;
    case 0x0386: goto L_0386;
    case 0x0387: goto L_0387;
    case 0x0388: goto L_0388;
    case 0x038A: goto L_038A;
    case 0x038E: goto L_038E;
    case 0x038F: goto L_038F;
    case 0x0390: goto L_0390;
    case 0x0392: goto L_0392;
    case 0x0394: goto L_0394;
    case 0x0397: goto L_0397;
    case 0x039A: goto L_039A;
    case 0x039E: goto L_039E;
    case 0x039F: goto L_039F;
    case 0x03A1: goto L_03A1;
    case 0x03A2: goto L_03A2;
    case 0x03A3: goto L_03A3;
    case 0x03A6: goto L_03A6;
    case 0x03A9: goto L_03A9;
    case 0x03AA: goto L_03AA;
    case 0x03AB: goto L_03AB;
    case 0x03AD: goto L_03AD;
    case 0x03B0: goto L_03B0;
    case 0x03B3: goto L_03B3;
    case 0x03B6: goto L_03B6;
    case 0x03B7: goto L_03B7;
    case 0x03BA: goto L_03BA;
    case 0x03BB: goto L_03BB;
    case 0x03BE: goto L_03BE;
    case 0x03C1: goto L_03C1;
    case 0x03C2: goto L_03C2;
    case 0x03C4: goto L_03C4;
    case 0x03C7: goto L_03C7;
    case 0x03CA: goto L_03CA;
    case 0x03CC: goto L_03CC;
    case 0x03CE: goto L_03CE;
    case 0x03D1: goto L_03D1;
    case 0x03D4: goto L_03D4;
    case 0x03D7: goto L_03D7;
    case 0x03D9: goto L_03D9;
    case 0x03DA: goto L_03DA;
    case 0x03DC: goto L_03DC;
    case 0x03DF: goto L_03DF;
    case 0x03E1: goto L_03E1;
    case 0x03E2: goto L_03E2;
    case 0x03E3: goto L_03E3;
    case 0x03E4: goto L_03E4;
    case 0x03E5: goto L_03E5;
    case 0x03E7: goto L_03E7;
    case 0x03E8: goto L_03E8;
    case 0x03EA: goto L_03EA;
    case 0x03EB: goto L_03EB;
    case 0x03EC: goto L_03EC;
    case 0x03ED: goto L_03ED;
    case 0x03EE: goto L_03EE;
    case 0x03EF: goto L_03EF;
    case 0x03F2: goto L_03F2;
    case 0x03F3: goto L_03F3;
    case 0x03F4: goto L_03F4;
    case 0x03F7: goto L_03F7;
    case 0x03FA: goto L_03FA;
    case 0x03FB: goto L_03FB;
    case 0x03FE: goto L_03FE;
    case 0x0401: goto L_0401;
    case 0x0403: goto L_0403;
    case 0x0406: goto L_0406;
    case 0x0409: goto L_0409;
    case 0x040B: goto L_040B;
    case 0x040C: goto L_040C;
    case 0x040E: goto L_040E;
    case 0x0410: goto L_0410;
    case 0x0413: goto L_0413;
    case 0x0415: goto L_0415;
    case 0x0418: goto L_0418;
    case 0x0419: goto L_0419;
    case 0x041A: goto L_041A;
    case 0x041D: goto L_041D;
    case 0x041F: goto L_041F;
    case 0x0422: goto L_0422;
    case 0x0424: goto L_0424;
    case 0x0427: goto L_0427;
    case 0x0428: goto L_0428;
    case 0x0429: goto L_0429;
    case 0x042C: goto L_042C;
    case 0x042D: goto L_042D;
    case 0x0430: goto L_0430;
    case 0x0433: goto L_0433;
    case 0x0434: goto L_0434;
    case 0x0438: goto L_0438;
    case 0x043B: goto L_043B;
    case 0x043E: goto L_043E;
    case 0x0441: goto L_0441;
    case 0x0444: goto L_0444;
    case 0x0447: goto L_0447;
    case 0x044A: goto L_044A;
    case 0x044C: goto L_044C;
    case 0x044F: goto L_044F;
    case 0x0450: goto L_0450;
    case 0x0452: goto L_0452;
    case 0x0458: goto L_0458;
    case 0x045C: goto L_045C;
    case 0x045F: goto L_045F;
    case 0x0462: goto L_0462;
    case 0x0465: goto L_0465;
    case 0x0468: goto L_0468;
    case 0x046B: goto L_046B;
    case 0x046C: goto L_046C;
    case 0x046E: goto L_046E;
    case 0x0470: goto L_0470;
    case 0x0472: goto L_0472;
    case 0x0475: goto L_0475;
    case 0x0478: goto L_0478;
    case 0x047A: goto L_047A;
    case 0x047D: goto L_047D;
    case 0x047F: goto L_047F;
    case 0x0480: goto L_0480;
    case 0x0483: goto L_0483;
    case 0x0486: goto L_0486;
    case 0x0488: goto L_0488;
    case 0x0489: goto L_0489;
    case 0x048C: goto L_048C;
    case 0x0490: goto L_0490;
    case 0x0492: goto L_0492;
    case 0x0496: goto L_0496;
    case 0x0498: goto L_0498;
    case 0x049A: goto L_049A;
    case 0x049C: goto L_049C;
    case 0x049E: goto L_049E;
    case 0x04A0: goto L_04A0;
    case 0x04A2: goto L_04A2;
    case 0x04A5: goto L_04A5;
    case 0x04A6: goto L_04A6;
    case 0x04A7: goto L_04A7;
    case 0x04AA: goto L_04AA;
    case 0x04AD: goto L_04AD;
    case 0x04AE: goto L_04AE;
    case 0x04AF: goto L_04AF;
    case 0x04B0: goto L_04B0;
    case 0x04B1: goto L_04B1;
    case 0x04B3: goto L_04B3;
    case 0x04B4: goto L_04B4;
    case 0x04B7: goto L_04B7;
    case 0x04B8: goto L_04B8;
    case 0x04BB: goto L_04BB;
    case 0x04BC: goto L_04BC;
    case 0x04BF: goto L_04BF;
    case 0x04C1: goto L_04C1;
    case 0x04C4: goto L_04C4;
    case 0x04C6: goto L_04C6;
    case 0x04C8: goto L_04C8;
    case 0x04CA: goto L_04CA;
    case 0x04CB: goto L_04CB;
    case 0x04CD: goto L_04CD;
    case 0x04D0: goto L_04D0;
    case 0x04D2: goto L_04D2;
    case 0x04D4: goto L_04D4;
    case 0x04D6: goto L_04D6;
    case 0x04D8: goto L_04D8;
    case 0x04DA: goto L_04DA;
    case 0x04DC: goto L_04DC;
    case 0x04DE: goto L_04DE;
    case 0x04E0: goto L_04E0;
    case 0x04E2: goto L_04E2;
    case 0x04E4: goto L_04E4;
    case 0x04E6: goto L_04E6;
    case 0x04E8: goto L_04E8;
    case 0x04EA: goto L_04EA;
    case 0x04EC: goto L_04EC;
    case 0x04EE: goto L_04EE;
    case 0x04F0: goto L_04F0;
    case 0x04F2: goto L_04F2;
    case 0x04F3: goto L_04F3;
    case 0x04F4: goto L_04F4;
    case 0x04F6: goto L_04F6;
    case 0x04F7: goto L_04F7;
    case 0x04F8: goto L_04F8;
    case 0x04F9: goto L_04F9;
    case 0x04FA: goto L_04FA;
    case 0x04FB: goto L_04FB;
    case 0x04FC: goto L_04FC;
    case 0x04FD: goto L_04FD;
    case 0x04FE: goto L_04FE;
    case 0x0501: goto L_0501;
    case 0x0504: goto L_0504;
    case 0x0505: goto L_0505;
    case 0x0507: goto L_0507;
    case 0x0509: goto L_0509;
    case 0x050A: goto L_050A;
    case 0x050C: goto L_050C;
    case 0x050F: goto L_050F;
    case 0x0511: goto L_0511;
    case 0x0513: goto L_0513;
    case 0x0515: goto L_0515;
    case 0x0517: goto L_0517;
    case 0x0519: goto L_0519;
    case 0x051B: goto L_051B;
    case 0x051D: goto L_051D;
    case 0x051F: goto L_051F;
    case 0x0521: goto L_0521;
    case 0x0523: goto L_0523;
    case 0x0525: goto L_0525;
    case 0x0527: goto L_0527;
    case 0x0529: goto L_0529;
    case 0x052B: goto L_052B;
    case 0x052D: goto L_052D;
    case 0x052F: goto L_052F;
    case 0x0531: goto L_0531;
    case 0x0532: goto L_0532;
    case 0x0533: goto L_0533;
    case 0x0535: goto L_0535;
    case 0x0536: goto L_0536;
    case 0x0537: goto L_0537;
    case 0x0538: goto L_0538;
    case 0x0539: goto L_0539;
    case 0x053A: goto L_053A;
    case 0x053B: goto L_053B;
    case 0x053C: goto L_053C;
    case 0x053D: goto L_053D;
    case 0x0540: goto L_0540;
    case 0x0543: goto L_0543;
    case 0x0544: goto L_0544;
    case 0x0547: goto L_0547;
    case 0x0549: goto L_0549;
    case 0x054B: goto L_054B;
    case 0x054F: goto L_054F;
    case 0x0551: goto L_0551;
    case 0x0552: goto L_0552;
    case 0x0554: goto L_0554;
    case 0x0555: goto L_0555;
    case 0x0558: goto L_0558;
    case 0x055A: goto L_055A;
    case 0x055B: goto L_055B;
    case 0x055E: goto L_055E;
    case 0x0561: goto L_0561;
    case 0x0564: goto L_0564;
    case 0x0565: goto L_0565;
    case 0x0566: goto L_0566;
    case 0x0569: goto L_0569;
    case 0x056C: goto L_056C;
    case 0x056F: goto L_056F;
    case 0x0570: goto L_0570;
    case 0x0572: goto L_0572;
    case 0x0575: goto L_0575;
    case 0x0576: goto L_0576;
    case 0x0579: goto L_0579;
    case 0x057A: goto L_057A;
    case 0x057D: goto L_057D;
    case 0x057E: goto L_057E;
    case 0x0581: goto L_0581;
    case 0x0582: goto L_0582;
    case 0x0585: goto L_0585;
    case 0x0586: goto L_0586;
    case 0x0589: goto L_0589;
    case 0x058A: goto L_058A;
    case 0x058D: goto L_058D;
    case 0x058E: goto L_058E;
    case 0x0591: goto L_0591;
    case 0x0592: goto L_0592;
    case 0x0595: goto L_0595;
    case 0x0596: goto L_0596;
    case 0x0599: goto L_0599;
    case 0x059A: goto L_059A;
    case 0x059D: goto L_059D;
    case 0x059E: goto L_059E;
    case 0x05A1: goto L_05A1;
    case 0x05A2: goto L_05A2;
    case 0x05A5: goto L_05A5;
    case 0x05A6: goto L_05A6;
    case 0x05A9: goto L_05A9;
    case 0x05AA: goto L_05AA;
    case 0x05AD: goto L_05AD;
    case 0x05AE: goto L_05AE;
    case 0x05B1: goto L_05B1;
    case 0x05B2: goto L_05B2;
    case 0x05B5: goto L_05B5;
    case 0x05B6: goto L_05B6;
    case 0x05B9: goto L_05B9;
    case 0x05BA: goto L_05BA;
    case 0x05BD: goto L_05BD;
    case 0x05C0: goto L_05C0;
    case 0x05C3: goto L_05C3;
    case 0x05C6: goto L_05C6;
    case 0x05CA: goto L_05CA;
    case 0x05CD: goto L_05CD;
    case 0x05CE: goto L_05CE;
    case 0x05D0: goto L_05D0;
    case 0x05D1: goto L_05D1;
    case 0x05D4: goto L_05D4;
    case 0x05D7: goto L_05D7;
    case 0x05D9: goto L_05D9;
    case 0x05DA: goto L_05DA;
    case 0x05DD: goto L_05DD;
    case 0x05E0: goto L_05E0;
    case 0x05E1: goto L_05E1;
    case 0x05E4: goto L_05E4;
    case 0x05E8: goto L_05E8;
    case 0x05EB: goto L_05EB;
    case 0x05EF: goto L_05EF;
    case 0x05F2: goto L_05F2;
    case 0x05F5: goto L_05F5;
    case 0x05F6: goto L_05F6;
    case 0x05F8: goto L_05F8;
    case 0x05FC: goto L_05FC;
    case 0x05FF: goto L_05FF;
    case 0x0603: goto L_0603;
    case 0x0606: goto L_0606;
    case 0x060A: goto L_060A;
    case 0x060E: goto L_060E;
    case 0x0612: goto L_0612;
    case 0x0613: goto L_0613;
    case 0x0616: goto L_0616;
    case 0x0619: goto L_0619;
    case 0x061A: goto L_061A;
    case 0x061D: goto L_061D;
    case 0x061E: goto L_061E;
    case 0x0621: goto L_0621;
    case 0x0623: goto L_0623;
    case 0x0625: goto L_0625;
    case 0x0628: goto L_0628;
    case 0x062A: goto L_062A;
    case 0x062D: goto L_062D;
    case 0x0630: goto L_0630;
    case 0x0631: goto L_0631;
    case 0x0633: goto L_0633;
    case 0x0635: goto L_0635;
    case 0x0637: goto L_0637;
    case 0x063A: goto L_063A;
    case 0x063D: goto L_063D;
    case 0x0640: goto L_0640;
    case 0x0643: goto L_0643;
    case 0x0646: goto L_0646;
    case 0x0649: goto L_0649;
    case 0x064C: goto L_064C;
    case 0x064E: goto L_064E;
    case 0x0650: goto L_0650;
    case 0x0653: goto L_0653;
    case 0x0655: goto L_0655;
    case 0x0658: goto L_0658;
    case 0x065B: goto L_065B;
    case 0x065C: goto L_065C;
    case 0x065E: goto L_065E;
    case 0x0660: goto L_0660;
    case 0x0662: goto L_0662;
    case 0x0664: goto L_0664;
    case 0x0666: goto L_0666;
    case 0x0667: goto L_0667;
    case 0x066A: goto L_066A;
    case 0x066D: goto L_066D;
    case 0x0670: goto L_0670;
    case 0x0673: goto L_0673;
    case 0x0676: goto L_0676;
    case 0x0679: goto L_0679;
    case 0x067C: goto L_067C;
    case 0x067F: goto L_067F;
    case 0x0680: goto L_0680;
    case 0x0681: goto L_0681;
    case 0x0683: goto L_0683;
    case 0x0685: goto L_0685;
    case 0x0688: goto L_0688;
    case 0x068B: goto L_068B;
    case 0x068E: goto L_068E;
    case 0x0690: goto L_0690;
    case 0x0693: goto L_0693;
    case 0x0696: goto L_0696;
    case 0x0699: goto L_0699;
    case 0x069A: goto L_069A;
    case 0x069C: goto L_069C;
    case 0x06A0: goto L_06A0;
    case 0x06A3: goto L_06A3;
    case 0x06A7: goto L_06A7;
    case 0x06A9: goto L_06A9;
    case 0x06AC: goto L_06AC;
    case 0x06AF: goto L_06AF;
    case 0x06B1: goto L_06B1;
    case 0x06B2: goto L_06B2;
    case 0x06B4: goto L_06B4;
    case 0x06B7: goto L_06B7;
    case 0x06B9: goto L_06B9;
    case 0x06BA: goto L_06BA;
    case 0x06BD: goto L_06BD;
    case 0x06BF: goto L_06BF;
    case 0x06C1: goto L_06C1;
    case 0x06C3: goto L_06C3;
    case 0x06C5: goto L_06C5;
    case 0x06C9: goto L_06C9;
    case 0x06CC: goto L_06CC;
    case 0x06D0: goto L_06D0;
    case 0x06D3: goto L_06D3;
    case 0x06D6: goto L_06D6;
    case 0x06D9: goto L_06D9;
    case 0x06DC: goto L_06DC;
    case 0x06DF: goto L_06DF;
    case 0x06E1: goto L_06E1;
    case 0x06E2: goto L_06E2;
    case 0x06E5: goto L_06E5;
    case 0x06E6: goto L_06E6;
    case 0x06E8: goto L_06E8;
    case 0x06EB: goto L_06EB;
    case 0x06EF: goto L_06EF;
    case 0x06F0: goto L_06F0;
    case 0x06F2: goto L_06F2;
    case 0x06F4: goto L_06F4;
    case 0x06F7: goto L_06F7;
    case 0x06FA: goto L_06FA;
    case 0x06FD: goto L_06FD;
    case 0x0700: goto L_0700;
    case 0x0704: goto L_0704;
    case 0x0706: goto L_0706;
    case 0x0709: goto L_0709;
    case 0x070C: goto L_070C;
    case 0x0710: goto L_0710;
    case 0x0713: goto L_0713;
    case 0x0716: goto L_0716;
    case 0x0717: goto L_0717;
    case 0x071A: goto L_071A;
    case 0x071B: goto L_071B;
    case 0x071D: goto L_071D;
    case 0x0720: goto L_0720;
    case 0x0721: goto L_0721;
    case 0x0722: goto L_0722;
    case 0x0725: goto L_0725;
    case 0x0728: goto L_0728;
    case 0x0729: goto L_0729;
    case 0x072C: goto L_072C;
    case 0x072D: goto L_072D;
    case 0x072E: goto L_072E;
    case 0x0730: goto L_0730;
    case 0x0732: goto L_0732;
    case 0x0733: goto L_0733;
    case 0x0736: goto L_0736;
    case 0x0737: goto L_0737;
    case 0x073A: goto L_073A;
    case 0x073D: goto L_073D;
    case 0x073E: goto L_073E;
    case 0x0741: goto L_0741;
    case 0x0744: goto L_0744;
    case 0x0745: goto L_0745;
    case 0x0748: goto L_0748;
    case 0x074B: goto L_074B;
    case 0x074E: goto L_074E;
    case 0x074F: goto L_074F;
    case 0x0752: goto L_0752;
    case 0x0755: goto L_0755;
    case 0x0756: goto L_0756;
    case 0x0759: goto L_0759;
    case 0x075A: goto L_075A;
    case 0x075C: goto L_075C;
    case 0x075D: goto L_075D;
    case 0x075F: goto L_075F;
    case 0x0761: goto L_0761;
    case 0x0762: goto L_0762;
    case 0x0764: goto L_0764;
    case 0x0765: goto L_0765;
    case 0x0767: goto L_0767;
    case 0x0769: goto L_0769;
    case 0x076A: goto L_076A;
    case 0x076C: goto L_076C;
    case 0x076D: goto L_076D;
    case 0x076F: goto L_076F;
    case 0x0771: goto L_0771;
    case 0x0773: goto L_0773;
    case 0x0774: goto L_0774;
    case 0x0776: goto L_0776;
    case 0x0777: goto L_0777;
    case 0x0779: goto L_0779;
    case 0x077B: goto L_077B;
    case 0x077D: goto L_077D;
    case 0x077E: goto L_077E;
    case 0x0780: goto L_0780;
    case 0x0781: goto L_0781;
    case 0x0783: goto L_0783;
    case 0x0785: goto L_0785;
    case 0x0786: goto L_0786;
    case 0x0788: goto L_0788;
    case 0x078B: goto L_078B;
    case 0x078C: goto L_078C;
    case 0x078E: goto L_078E;
    case 0x0790: goto L_0790;
    case 0x0792: goto L_0792;
    case 0x0795: goto L_0795;
    case 0x0798: goto L_0798;
    case 0x079B: goto L_079B;
    case 0x079C: goto L_079C;
    case 0x079E: goto L_079E;
    case 0x07A1: goto L_07A1;
    case 0x07A2: goto L_07A2;
    case 0x07A5: goto L_07A5;
    case 0x07A6: goto L_07A6;
    case 0x07A9: goto L_07A9;
    case 0x07AA: goto L_07AA;
    case 0x07AD: goto L_07AD;
    case 0x07AE: goto L_07AE;
    case 0x07AF: goto L_07AF;
    case 0x07B1: goto L_07B1;
    case 0x07B4: goto L_07B4;
    case 0x07B6: goto L_07B6;
    case 0x07B9: goto L_07B9;
    case 0x07BB: goto L_07BB;
    case 0x07BE: goto L_07BE;
    case 0x07C0: goto L_07C0;
    case 0x07C3: goto L_07C3;
    case 0x07C5: goto L_07C5;
    case 0x07C7: goto L_07C7;
    case 0x07C9: goto L_07C9;
    case 0x07CB: goto L_07CB;
    case 0x07CE: goto L_07CE;
    case 0x07CF: goto L_07CF;
    case 0x07D2: goto L_07D2;
    case 0x07D5: goto L_07D5;
    case 0x07D8: goto L_07D8;
    case 0x07DB: goto L_07DB;
    case 0x07DD: goto L_07DD;
    case 0x07DE: goto L_07DE;
    case 0x07DF: goto L_07DF;
    case 0x07E2: goto L_07E2;
    case 0x07E3: goto L_07E3;
    case 0x07E5: goto L_07E5;
    case 0x07E8: goto L_07E8;
    case 0x07E9: goto L_07E9;
    case 0x07EB: goto L_07EB;
    case 0x07EC: goto L_07EC;
    case 0x07EF: goto L_07EF;
    case 0x07F0: goto L_07F0;
    case 0x07F2: goto L_07F2;
    case 0x07F5: goto L_07F5;
    case 0x07F8: goto L_07F8;
    case 0x07FA: goto L_07FA;
    case 0x07FC: goto L_07FC;
    case 0x07FD: goto L_07FD;
    case 0x0800: goto L_0800;
    case 0x0801: goto L_0801;
    case 0x0803: goto L_0803;
    case 0x0806: goto L_0806;
    case 0x0809: goto L_0809;
    case 0x080C: goto L_080C;
    case 0x080D: goto L_080D;
    case 0x080F: goto L_080F;
    case 0x0813: goto L_0813;
    case 0x0816: goto L_0816;
    case 0x0817: goto L_0817;
    case 0x081B: goto L_081B;
    case 0x081E: goto L_081E;
    case 0x0822: goto L_0822;
    case 0x0825: goto L_0825;
    case 0x0826: goto L_0826;
    case 0x0828: goto L_0828;
    case 0x082B: goto L_082B;
    case 0x082D: goto L_082D;
    case 0x082E: goto L_082E;
    case 0x0831: goto L_0831;
    case 0x0833: goto L_0833;
    case 0x0835: goto L_0835;
    case 0x0837: goto L_0837;
    case 0x0839: goto L_0839;
    case 0x083B: goto L_083B;
    case 0x083D: goto L_083D;
    case 0x083F: goto L_083F;
    case 0x0841: goto L_0841;
    case 0x0843: goto L_0843;
    case 0x0846: goto L_0846;
    case 0x0848: goto L_0848;
    case 0x084A: goto L_084A;
    case 0x084D: goto L_084D;
    case 0x084F: goto L_084F;
    case 0x0851: goto L_0851;
    case 0x0853: goto L_0853;
    case 0x0855: goto L_0855;
    case 0x0856: goto L_0856;
    case 0x0859: goto L_0859;
    case 0x085B: goto L_085B;
    case 0x085E: goto L_085E;
    case 0x0860: goto L_0860;
    case 0x0864: goto L_0864;
    case 0x0868: goto L_0868;
    case 0x086B: goto L_086B;
    case 0x086D: goto L_086D;
    case 0x086F: goto L_086F;
    case 0x0871: goto L_0871;
    case 0x0875: goto L_0875;
    case 0x0879: goto L_0879;
    case 0x087B: goto L_087B;
    case 0x087D: goto L_087D;
    case 0x087E: goto L_087E;
    case 0x0882: goto L_0882;
    case 0x0884: goto L_0884;
    case 0x0886: goto L_0886;
    case 0x088A: goto L_088A;
    case 0x088C: goto L_088C;
    case 0x0890: goto L_0890;
    case 0x0891: goto L_0891;
    case 0x0895: goto L_0895;
    case 0x0897: goto L_0897;
    case 0x089B: goto L_089B;
    case 0x089E: goto L_089E;
    case 0x08A0: goto L_08A0;
    case 0x08A3: goto L_08A3;
    case 0x08A5: goto L_08A5;
    case 0x08A8: goto L_08A8;
    case 0x08AA: goto L_08AA;
    case 0x08AB: goto L_08AB;
    case 0x08AD: goto L_08AD;
    case 0x08AF: goto L_08AF;
    case 0x08B1: goto L_08B1;
    case 0x08B3: goto L_08B3;
    case 0x08B5: goto L_08B5;
    case 0x08B7: goto L_08B7;
    case 0x08BB: goto L_08BB;
    case 0x08BD: goto L_08BD;
    case 0x08C3: goto L_08C3;
    case 0x08C4: goto L_08C4;
    case 0x08C6: goto L_08C6;
    case 0x08C8: goto L_08C8;
    case 0x08CB: goto L_08CB;
    case 0x08CC: goto L_08CC;
    case 0x08CD: goto L_08CD;
    case 0x08D0: goto L_08D0;
    case 0x08D2: goto L_08D2;
    case 0x08D4: goto L_08D4;
    case 0x08D6: goto L_08D6;
    case 0x08D8: goto L_08D8;
    case 0x08DB: goto L_08DB;
    case 0x08DE: goto L_08DE;
    case 0x08E0: goto L_08E0;
    case 0x08E2: goto L_08E2;
    case 0x08E3: goto L_08E3;
    case 0x08E4: goto L_08E4;
    case 0x08E6: goto L_08E6;
    case 0x08E9: goto L_08E9;
    case 0x08EC: goto L_08EC;
    case 0x08EF: goto L_08EF;
    case 0x08F2: goto L_08F2;
    case 0x08F4: goto L_08F4;
    case 0x08F7: goto L_08F7;
    case 0x08FA: goto L_08FA;
    case 0x08FD: goto L_08FD;
    case 0x0900: goto L_0900;
    case 0x0903: goto L_0903;
    case 0x0906: goto L_0906;
    case 0x0908: goto L_0908;
    case 0x090B: goto L_090B;
    case 0x090D: goto L_090D;
    case 0x090F: goto L_090F;
    case 0x0912: goto L_0912;
    case 0x0915: goto L_0915;
    case 0x0918: goto L_0918;
    case 0x091A: goto L_091A;
    case 0x091D: goto L_091D;
    case 0x0920: goto L_0920;
    case 0x0922: goto L_0922;
    case 0x0924: goto L_0924;
    case 0x0927: goto L_0927;
    case 0x0929: goto L_0929;
    case 0x092A: goto L_092A;
    case 0x092B: goto L_092B;
    case 0x092D: goto L_092D;
    case 0x0930: goto L_0930;
    case 0x0933: goto L_0933;
    case 0x0936: goto L_0936;
    case 0x0939: goto L_0939;
    case 0x093C: goto L_093C;
    case 0x093F: goto L_093F;
    case 0x0942: goto L_0942;
    case 0x0945: goto L_0945;
    case 0x0948: goto L_0948;
    case 0x0949: goto L_0949;
    case 0x094C: goto L_094C;
    case 0x094D: goto L_094D;
    case 0x0950: goto L_0950;
    case 0x0953: goto L_0953;
    case 0x0955: goto L_0955;
    case 0x0958: goto L_0958;
    case 0x095B: goto L_095B;
    case 0x095D: goto L_095D;
    case 0x0960: goto L_0960;
    case 0x0962: goto L_0962;
    case 0x0965: goto L_0965;
    case 0x0967: goto L_0967;
    case 0x096A: goto L_096A;
    case 0x096C: goto L_096C;
    case 0x096F: goto L_096F;
    case 0x0971: goto L_0971;
    case 0x0974: goto L_0974;
    case 0x0976: goto L_0976;
    case 0x0979: goto L_0979;
    case 0x097B: goto L_097B;
    case 0x097E: goto L_097E;
    case 0x0980: goto L_0980;
    case 0x0983: goto L_0983;
    case 0x0985: goto L_0985;
    case 0x0988: goto L_0988;
    case 0x098A: goto L_098A;
    case 0x098D: goto L_098D;
    case 0x098F: goto L_098F;
    case 0x0992: goto L_0992;
    case 0x0994: goto L_0994;
    case 0x0997: goto L_0997;
    case 0x0999: goto L_0999;
    case 0x099C: goto L_099C;
    case 0x099E: goto L_099E;
    case 0x09A1: goto L_09A1;
    case 0x09A3: goto L_09A3;
    case 0x09A6: goto L_09A6;
    case 0x09A8: goto L_09A8;
    case 0x09AB: goto L_09AB;
    case 0x09AD: goto L_09AD;
    case 0x09B0: goto L_09B0;
    case 0x09B2: goto L_09B2;
    case 0x09B5: goto L_09B5;
    case 0x09B7: goto L_09B7;
    case 0x09BA: goto L_09BA;
    case 0x09BC: goto L_09BC;
    case 0x09BF: goto L_09BF;
    case 0x09C1: goto L_09C1;
    case 0x09C4: goto L_09C4;
    case 0x09C6: goto L_09C6;
    case 0x09C9: goto L_09C9;
    case 0x09CB: goto L_09CB;
    case 0x09CE: goto L_09CE;
    case 0x09D0: goto L_09D0;
    case 0x09D3: goto L_09D3;
    case 0x09D6: goto L_09D6;
    case 0x09D9: goto L_09D9;
    case 0x09DA: goto L_09DA;
    case 0x09DD: goto L_09DD;
    case 0x09E0: goto L_09E0;
    case 0x09E3: goto L_09E3;
    case 0x09E4: goto L_09E4;
    case 0x09E7: goto L_09E7;
    case 0x09EA: goto L_09EA;
    case 0x09ED: goto L_09ED;
    case 0x09EE: goto L_09EE;
    case 0x09F1: goto L_09F1;
    case 0x09F2: goto L_09F2;
    case 0x09F5: goto L_09F5;
    case 0x09F8: goto L_09F8;
    case 0x09FB: goto L_09FB;
    case 0x09FE: goto L_09FE;
    case 0x0A01: goto L_0A01;
    case 0x0A04: goto L_0A04;
    case 0x0A07: goto L_0A07;
    case 0x0A0A: goto L_0A0A;
    case 0x0A0D: goto L_0A0D;
    case 0x0A10: goto L_0A10;
    case 0x0A13: goto L_0A13;
    case 0x0A14: goto L_0A14;
    case 0x0A17: goto L_0A17;
    case 0x0A18: goto L_0A18;
    case 0x0A1A: goto L_0A1A;
    case 0x0A1E: goto L_0A1E;
    case 0x0A21: goto L_0A21;
    case 0x0A23: goto L_0A23;
    case 0x0A27: goto L_0A27;
    case 0x0A29: goto L_0A29;
    case 0x0A2C: goto L_0A2C;
    case 0x0A2D: goto L_0A2D;
    case 0x0A2F: goto L_0A2F;
    case 0x0A32: goto L_0A32;
    case 0x0A33: goto L_0A33;
    case 0x0A35: goto L_0A35;
    case 0x0A36: goto L_0A36;
    case 0x0A39: goto L_0A39;
    case 0x0A3C: goto L_0A3C;
    case 0x0A3E: goto L_0A3E;
    case 0x0A3F: goto L_0A3F;
    case 0x0A40: goto L_0A40;
    case 0x0A42: goto L_0A42;
    case 0x0A45: goto L_0A45;
    case 0x0A48: goto L_0A48;
    case 0x0A4B: goto L_0A4B;
    case 0x0A4E: goto L_0A4E;
    case 0x0A51: goto L_0A51;
    case 0x0A54: goto L_0A54;
    case 0x0A57: goto L_0A57;
    case 0x0A58: goto L_0A58;
    case 0x0A5B: goto L_0A5B;
    case 0x0A5E: goto L_0A5E;
    case 0x0A62: goto L_0A62;
    case 0x0A65: goto L_0A65;
    case 0x0A66: goto L_0A66;
    case 0x0A67: goto L_0A67;
    case 0x0A6A: goto L_0A6A;
    case 0x0A6D: goto L_0A6D;
    case 0x0A70: goto L_0A70;
    case 0x0A73: goto L_0A73;
    case 0x0A74: goto L_0A74;
    case 0x0A76: goto L_0A76;
    case 0x0A7A: goto L_0A7A;
    case 0x0A7D: goto L_0A7D;
    case 0x0A81: goto L_0A81;
    case 0x0A84: goto L_0A84;
    case 0x0A87: goto L_0A87;
    case 0x0A8A: goto L_0A8A;
    case 0x0A8D: goto L_0A8D;
    case 0x0A90: goto L_0A90;
    case 0x0A93: goto L_0A93;
    case 0x0A96: goto L_0A96;
    case 0x0A99: goto L_0A99;
    case 0x0A9B: goto L_0A9B;
    case 0x0A9E: goto L_0A9E;
    case 0x0A9F: goto L_0A9F;
    case 0x0AA0: goto L_0AA0;
    case 0x0AA2: goto L_0AA2;
    case 0x0AB1: goto L_0AB1;
    case 0x0AB5: goto L_0AB5;
    case 0x0AB7: goto L_0AB7;
    case 0x0ABA: goto L_0ABA;
    case 0x0ABE: goto L_0ABE;
    case 0x0AC0: goto L_0AC0;
    case 0x0AC1: goto L_0AC1;
    case 0x0AC3: goto L_0AC3;
    case 0x0AC6: goto L_0AC6;
    case 0x0AC9: goto L_0AC9;
    case 0x0ACC: goto L_0ACC;
    case 0x0ACF: goto L_0ACF;
    case 0x0AD2: goto L_0AD2;
    case 0x0AD5: goto L_0AD5;
    case 0x0AD6: goto L_0AD6;
    case 0x0AD8: goto L_0AD8;
    case 0x0ADC: goto L_0ADC;
    case 0x0ADF: goto L_0ADF;
    case 0x0AE3: goto L_0AE3;
    case 0x0AE6: goto L_0AE6;
    case 0x0AE9: goto L_0AE9;
    case 0x0AEC: goto L_0AEC;
    case 0x0AEF: goto L_0AEF;
    case 0x0AF2: goto L_0AF2;
    case 0x0AF6: goto L_0AF6;
    case 0x0AF9: goto L_0AF9;
    case 0x0AFB: goto L_0AFB;
    case 0x0AFF: goto L_0AFF;
    case 0x0B03: goto L_0B03;
    case 0x0B07: goto L_0B07;
    case 0x0B09: goto L_0B09;
    case 0x0B0A: goto L_0B0A;
    case 0x0B0C: goto L_0B0C;
    case 0x0B0F: goto L_0B0F;
    case 0x0B12: goto L_0B12;
    case 0x0B15: goto L_0B15;
    case 0x0B16: goto L_0B16;
    case 0x0B19: goto L_0B19;
    case 0x0B1A: goto L_0B1A;
    case 0x0B1D: goto L_0B1D;
    case 0x0B1E: goto L_0B1E;
    case 0x0B22: goto L_0B22;
    case 0x0B25: goto L_0B25;
    case 0x0B27: goto L_0B27;
    case 0x0B2B: goto L_0B2B;
    case 0x0B2D: goto L_0B2D;
    case 0x0B30: goto L_0B30;
    case 0x0B31: goto L_0B31;
    case 0x0B33: goto L_0B33;
    case 0x0B36: goto L_0B36;
    case 0x0B37: goto L_0B37;
    case 0x0B39: goto L_0B39;
    case 0x0B3B: goto L_0B3B;
    case 0x0B3D: goto L_0B3D;
    case 0x0B41: goto L_0B41;
    case 0x0B43: goto L_0B43;
    case 0x0B47: goto L_0B47;
    case 0x0B48: goto L_0B48;
    case 0x0B4B: goto L_0B4B;
    case 0x0B4D: goto L_0B4D;
    case 0x0B4F: goto L_0B4F;
    case 0x0B52: goto L_0B52;
    case 0x0B55: goto L_0B55;
    case 0x0B58: goto L_0B58;
    case 0x0B59: goto L_0B59;
    case 0x0B5A: goto L_0B5A;
    case 0x0B5C: goto L_0B5C;
    case 0x0B5F: goto L_0B5F;
    case 0x0B60: goto L_0B60;
    case 0x0B61: goto L_0B61;
    case 0x0B64: goto L_0B64;
    case 0x0B67: goto L_0B67;
    case 0x0B69: goto L_0B69;
    case 0x0B6A: goto L_0B6A;
    case 0x0B6D: goto L_0B6D;
    case 0x0B6E: goto L_0B6E;
    case 0x0B71: goto L_0B71;
    case 0x0B72: goto L_0B72;
    case 0x0B75: goto L_0B75;
    case 0x0B78: goto L_0B78;
    case 0x0B7C: goto L_0B7C;
    case 0x0B7F: goto L_0B7F;
    case 0x0B82: goto L_0B82;
    case 0x0B86: goto L_0B86;
    case 0x0B89: goto L_0B89;
    case 0x0B8D: goto L_0B8D;
    case 0x0B8F: goto L_0B8F;
    case 0x0B92: goto L_0B92;
    case 0x0B96: goto L_0B96;
    case 0x0B98: goto L_0B98;
    case 0x0B9C: goto L_0B9C;
    case 0x0B9E: goto L_0B9E;
    case 0x0BA2: goto L_0BA2;
    case 0x0BA3: goto L_0BA3;
    case 0x0BA4: goto L_0BA4;
    case 0x0BA6: goto L_0BA6;
    case 0x0BA8: goto L_0BA8;
    case 0x0BAB: goto L_0BAB;
    case 0x0BAE: goto L_0BAE;
    case 0x0BB1: goto L_0BB1;
    case 0x0BB4: goto L_0BB4;
    case 0x0BB7: goto L_0BB7;
    case 0x0BBA: goto L_0BBA;
    case 0x0BDF: goto L_0BDF;
    case 0x0BE1: goto L_0BE1;
    case 0x0BE4: goto L_0BE4;
    case 0x0BE5: goto L_0BE5;
    case 0x0BE7: goto L_0BE7;
    case 0x0BE9: goto L_0BE9;
    case 0x0BEC: goto L_0BEC;
    case 0x0BEF: goto L_0BEF;
    case 0x0BF0: goto L_0BF0;
    case 0x0BF2: goto L_0BF2;
    case 0x0BF4: goto L_0BF4;
    case 0x0BF7: goto L_0BF7;
    case 0x0BFA: goto L_0BFA;
    case 0x0BFE: goto L_0BFE;
    case 0x0C01: goto L_0C01;
    case 0x0C04: goto L_0C04;
    case 0x0C05: goto L_0C05;
    case 0x0C07: goto L_0C07;
    case 0x0C09: goto L_0C09;
    case 0x0C0C: goto L_0C0C;
    case 0x0C0F: goto L_0C0F;
    case 0x0C12: goto L_0C12;
    case 0x0C13: goto L_0C13;
    case 0x0C14: goto L_0C14;
    case 0x0C18: goto L_0C18;
    case 0x0C1C: goto L_0C1C;
    case 0x0C1F: goto L_0C1F;
    case 0x0C21: goto L_0C21;
    case 0x0C24: goto L_0C24;
    case 0x0C26: goto L_0C26;
    case 0x0C29: goto L_0C29;
    case 0x0C2B: goto L_0C2B;
    case 0x0C2D: goto L_0C2D;
    case 0x0C31: goto L_0C31;
    case 0x0C34: goto L_0C34;
    case 0x0C35: goto L_0C35;
    case 0x0C36: goto L_0C36;
    case 0x0C39: goto L_0C39;
    case 0x0C3C: goto L_0C3C;
    case 0x0C3D: goto L_0C3D;
    case 0x0C3E: goto L_0C3E;
    case 0x0C41: goto L_0C41;
    case 0x0C44: goto L_0C44;
    case 0x0C46: goto L_0C46;
    case 0x0C49: goto L_0C49;
    case 0x0C4D: goto L_0C4D;
    case 0x0C51: goto L_0C51;
    case 0x0C55: goto L_0C55;
    case 0x0C59: goto L_0C59;
    case 0x0C5D: goto L_0C5D;
    case 0x0C60: goto L_0C60;
    case 0x0C63: goto L_0C63;
    case 0x0C66: goto L_0C66;
    case 0x0C6A: goto L_0C6A;
    case 0x0C6E: goto L_0C6E;
    case 0x0C72: goto L_0C72;
    case 0x0C76: goto L_0C76;
    case 0x0C7A: goto L_0C7A;
    case 0x0C7E: goto L_0C7E;
    case 0x0C82: goto L_0C82;
    case 0x0C86: goto L_0C86;
    case 0x0C8A: goto L_0C8A;
    case 0x0C8E: goto L_0C8E;
    case 0x0C92: goto L_0C92;
    case 0x0C93: goto L_0C93;
    case 0x0C96: goto L_0C96;
    case 0x0C97: goto L_0C97;
    case 0x0C98: goto L_0C98;
    case 0x0C99: goto L_0C99;
    case 0x0C9A: goto L_0C9A;
    case 0x0C9C: goto L_0C9C;
    case 0x0C9E: goto L_0C9E;
    case 0x0CA0: goto L_0CA0;
    case 0x0CA4: goto L_0CA4;
    case 0x0CA7: goto L_0CA7;
    case 0x0CA9: goto L_0CA9;
    case 0x0CAD: goto L_0CAD;
    case 0x0CAF: goto L_0CAF;
    case 0x0CB3: goto L_0CB3;
    case 0x0CB5: goto L_0CB5;
    case 0x0CB7: goto L_0CB7;
    case 0x0CB9: goto L_0CB9;
    case 0x0CBC: goto L_0CBC;
    case 0x0CBE: goto L_0CBE;
    case 0x0CC2: goto L_0CC2;
    case 0x0CC6: goto L_0CC6;
    case 0x0CCA: goto L_0CCA;
    case 0x0CCC: goto L_0CCC;
    case 0x0CCD: goto L_0CCD;
    case 0x0CCF: goto L_0CCF;
    case 0x0CD2: goto L_0CD2;
    case 0x0CD3: goto L_0CD3;
    case 0x0CD7: goto L_0CD7;
    case 0x0CDA: goto L_0CDA;
    case 0x0CDC: goto L_0CDC;
    case 0x0CE0: goto L_0CE0;
    case 0x0CE2: goto L_0CE2;
    case 0x0CE6: goto L_0CE6;
    case 0x0CE8: goto L_0CE8;
    case 0x0CEB: goto L_0CEB;
    case 0x0CED: goto L_0CED;
    case 0x0CF1: goto L_0CF1;
    case 0x0CF3: goto L_0CF3;
    case 0x0CF4: goto L_0CF4;
    case 0x0CF6: goto L_0CF6;
    case 0x0CF9: goto L_0CF9;
    case 0x0CFB: goto L_0CFB;
    case 0x0CFF: goto L_0CFF;
    case 0x0D01: goto L_0D01;
    case 0x0D04: goto L_0D04;
    case 0x0D08: goto L_0D08;
    case 0x0D0A: goto L_0D0A;
    case 0x0D0D: goto L_0D0D;
    case 0x0D11: goto L_0D11;
    case 0x0D13: goto L_0D13;
    case 0x0D16: goto L_0D16;
    case 0x0D1A: goto L_0D1A;
    case 0x0D1C: goto L_0D1C;
    case 0x0D1F: goto L_0D1F;
    case 0x0D21: goto L_0D21;
    case 0x0D22: goto L_0D22;
    case 0x0D24: goto L_0D24;
    case 0x0D26: goto L_0D26;
    case 0x0D28: goto L_0D28;
    case 0x0D2A: goto L_0D2A;
    case 0x0D2C: goto L_0D2C;
    case 0x0D2E: goto L_0D2E;
    case 0x0D30: goto L_0D30;
    case 0x0D32: goto L_0D32;
    case 0x0D33: goto L_0D33;
    case 0x0D35: goto L_0D35;
    case 0x0D38: goto L_0D38;
    case 0x0D39: goto L_0D39;
    case 0x0D3B: goto L_0D3B;
    case 0x0D3E: goto L_0D3E;
    case 0x0D42: goto L_0D42;
    case 0x0D44: goto L_0D44;
    case 0x0D47: goto L_0D47;
    case 0x0D49: goto L_0D49;
    case 0x0D4A: goto L_0D4A;
    case 0x0D4B: goto L_0D4B;
    case 0x0D4D: goto L_0D4D;
    case 0x0D50: goto L_0D50;
    case 0x0D52: goto L_0D52;
    case 0x0D54: goto L_0D54;
    case 0x0D56: goto L_0D56;
    case 0x0D58: goto L_0D58;
    case 0x0D5A: goto L_0D5A;
    case 0x0D5C: goto L_0D5C;
    case 0x0D5F: goto L_0D5F;
    case 0x0D60: goto L_0D60;
    case 0x0D62: goto L_0D62;
    case 0x0D65: goto L_0D65;
    case 0x0D66: goto L_0D66;
    case 0x0D68: goto L_0D68;
    case 0x0D6A: goto L_0D6A;
    case 0x0D6D: goto L_0D6D;
    case 0x0D71: goto L_0D71;
    case 0x0D75: goto L_0D75;
    case 0x0D79: goto L_0D79;
    case 0x0D7B: goto L_0D7B;
    case 0x0D7E: goto L_0D7E;
    case 0x0D80: goto L_0D80;
    case 0x0D83: goto L_0D83;
    case 0x0D85: goto L_0D85;
    case 0x0D87: goto L_0D87;
    case 0x0D89: goto L_0D89;
    case 0x0D8C: goto L_0D8C;
    case 0x0D8F: goto L_0D8F;
    case 0x0D92: goto L_0D92;
    case 0x0D94: goto L_0D94;
    case 0x0D95: goto L_0D95;
    case 0x0D97: goto L_0D97;
    case 0x0D9A: goto L_0D9A;
    case 0x0D9C: goto L_0D9C;
    case 0x0D9E: goto L_0D9E;
    case 0x0DA0: goto L_0DA0;
    case 0x0DA2: goto L_0DA2;
    case 0x0DA4: goto L_0DA4;
    case 0x0DA5: goto L_0DA5;
    case 0x0DA6: goto L_0DA6;
    case 0x0DA8: goto L_0DA8;
    case 0x0DAA: goto L_0DAA;
    case 0x0DAC: goto L_0DAC;
    case 0x0DAD: goto L_0DAD;
    case 0x0DAE: goto L_0DAE;
    case 0x0DB0: goto L_0DB0;
    case 0x0DB2: goto L_0DB2;
    case 0x0DB3: goto L_0DB3;
    case 0x0DB6: goto L_0DB6;
    case 0x0DB7: goto L_0DB7;
    case 0x0DB8: goto L_0DB8;
    case 0x0DB9: goto L_0DB9;
    case 0x0DBA: goto L_0DBA;
    case 0x0DBC: goto L_0DBC;
    case 0x0DBE: goto L_0DBE;
    case 0x0DBF: goto L_0DBF;
    case 0x0DC0: goto L_0DC0;
    case 0x0DC2: goto L_0DC2;
    case 0x0DC4: goto L_0DC4;
    case 0x0DC5: goto L_0DC5;
    case 0x0DC8: goto L_0DC8;
    case 0x0DC9: goto L_0DC9;
    case 0x0DCA: goto L_0DCA;
    case 0x0DCB: goto L_0DCB;
    case 0x0DCC: goto L_0DCC;
    case 0x0DCE: goto L_0DCE;
    case 0x0DD0: goto L_0DD0;
    case 0x0DD1: goto L_0DD1;
    case 0x0DD2: goto L_0DD2;
    case 0x0DD4: goto L_0DD4;
    case 0x0DD6: goto L_0DD6;
    case 0x0DD7: goto L_0DD7;
    case 0x0DDA: goto L_0DDA;
    case 0x0DDB: goto L_0DDB;
    case 0x0DDC: goto L_0DDC;
    case 0x0DDD: goto L_0DDD;
    case 0x0DDE: goto L_0DDE;
    case 0x0DE0: goto L_0DE0;
    case 0x0DE2: goto L_0DE2;
    case 0x0DE3: goto L_0DE3;
    case 0x0DE4: goto L_0DE4;
    case 0x0DE6: goto L_0DE6;
    case 0x0DE8: goto L_0DE8;
    case 0x0DE9: goto L_0DE9;
    case 0x0DEC: goto L_0DEC;
    case 0x0DED: goto L_0DED;
    case 0x0DEE: goto L_0DEE;
    case 0x0DEF: goto L_0DEF;
    case 0x0DF0: goto L_0DF0;
    case 0x0DF1: goto L_0DF1;
    case 0x0DF4: goto L_0DF4;
    case 0x0DF8: goto L_0DF8;
    case 0x0DF9: goto L_0DF9;
    case 0x0DFD: goto L_0DFD;
    case 0x0DFF: goto L_0DFF;
    case 0x0E03: goto L_0E03;
    case 0x0E06: goto L_0E06;
    case 0x0E09: goto L_0E09;
    case 0x0E0B: goto L_0E0B;
    case 0x0E0E: goto L_0E0E;
    case 0x0E12: goto L_0E12;
    case 0x0E13: goto L_0E13;
    case 0x0E15: goto L_0E15;
    case 0x0E17: goto L_0E17;
    case 0x0E1B: goto L_0E1B;
    case 0x0E1D: goto L_0E1D;
    case 0x0E20: goto L_0E20;
    case 0x0E23: goto L_0E23;
    case 0x0E24: goto L_0E24;
    case 0x0E26: goto L_0E26;
    case 0x0E28: goto L_0E28;
    case 0x0E29: goto L_0E29;
    case 0x0E2A: goto L_0E2A;
    case 0x0E2B: goto L_0E2B;
    case 0x0E2E: goto L_0E2E;
    case 0x0E2F: goto L_0E2F;
    case 0x0E32: goto L_0E32;
    case 0x0E34: goto L_0E34;
    case 0x0E38: goto L_0E38;
    case 0x0E3A: goto L_0E3A;
    case 0x0E3E: goto L_0E3E;
    case 0x0E41: goto L_0E41;
    case 0x0E43: goto L_0E43;
    case 0x0E45: goto L_0E45;
    case 0x0E46: goto L_0E46;
    case 0x0E48: goto L_0E48;
    case 0x0E4A: goto L_0E4A;
    case 0x0E4C: goto L_0E4C;
    case 0x0E50: goto L_0E50;
    case 0x0E53: goto L_0E53;
    case 0x0E55: goto L_0E55;
    case 0x0E56: goto L_0E56;
    case 0x0E58: goto L_0E58;
    case 0x0E5A: goto L_0E5A;
    case 0x0E5C: goto L_0E5C;
    case 0x0E5E: goto L_0E5E;
    case 0x0E60: goto L_0E60;
    case 0x0E62: goto L_0E62;
    case 0x0E64: goto L_0E64;
    case 0x0E67: goto L_0E67;
    case 0x0E6B: goto L_0E6B;
    case 0x0E6D: goto L_0E6D;
    case 0x0E6F: goto L_0E6F;
    case 0x0E72: goto L_0E72;
    case 0x0E75: goto L_0E75;
    case 0x0E76: goto L_0E76;
    case 0x0E78: goto L_0E78;
    case 0x0E7A: goto L_0E7A;
    case 0x0E7D: goto L_0E7D;
    case 0x0E80: goto L_0E80;
    case 0x0E84: goto L_0E84;
    case 0x0E87: goto L_0E87;
    case 0x0E8A: goto L_0E8A;
    case 0x0E8B: goto L_0E8B;
    case 0x0E8D: goto L_0E8D;
    case 0x0E8F: goto L_0E8F;
    case 0x0E91: goto L_0E91;
    case 0x0E94: goto L_0E94;
    case 0x0E97: goto L_0E97;
    case 0x0E99: goto L_0E99;
    case 0x0E9C: goto L_0E9C;
    case 0x0E9D: goto L_0E9D;
    case 0x0EA0: goto L_0EA0;
    case 0x0EA1: goto L_0EA1;
    case 0x0EA2: goto L_0EA2;
    case 0x0EA5: goto L_0EA5;
    case 0x0EA6: goto L_0EA6;
    case 0x0EA9: goto L_0EA9;
    case 0x0EAC: goto L_0EAC;
    case 0x0ECA: goto L_0ECA;
    case 0x0ECE: goto L_0ECE;
    case 0x0ED1: goto L_0ED1;
    case 0x0ED4: goto L_0ED4;
    case 0x0ED6: goto L_0ED6;
    case 0x0ED7: goto L_0ED7;
    case 0x0ED9: goto L_0ED9;
    case 0x0EDB: goto L_0EDB;
    case 0x0EDD: goto L_0EDD;
    case 0x0EDF: goto L_0EDF;
    case 0x0EE2: goto L_0EE2;
    case 0x0EE4: goto L_0EE4;
    case 0x0EE6: goto L_0EE6;
    case 0x0EE8: goto L_0EE8;
    case 0x0EEA: goto L_0EEA;
    case 0x0EEC: goto L_0EEC;
    case 0x0EEE: goto L_0EEE;
    case 0x0EF0: goto L_0EF0;
    case 0x0EF3: goto L_0EF3;
    case 0x0EF5: goto L_0EF5;
    case 0x0EF7: goto L_0EF7;
    case 0x0EFA: goto L_0EFA;
    case 0x0EFD: goto L_0EFD;
    case 0x0EFE: goto L_0EFE;
    case 0x0F00: goto L_0F00;
    case 0x0F02: goto L_0F02;
    case 0x0F03: goto L_0F03;
    case 0x0F04: goto L_0F04;
    case 0x0F07: goto L_0F07;
    case 0x0F08: goto L_0F08;
    case 0x0F09: goto L_0F09;
    case 0x0F0C: goto L_0F0C;
    case 0x0F0D: goto L_0F0D;
    case 0x0F10: goto L_0F10;
    case 0x0F13: goto L_0F13;
    case 0x0F16: goto L_0F16;
    case 0x0F1A: goto L_0F1A;
    case 0x0F1C: goto L_0F1C;
    case 0x0F1E: goto L_0F1E;
    case 0x0F20: goto L_0F20;
    case 0x0F23: goto L_0F23;
    case 0x0F26: goto L_0F26;
    case 0x0F29: goto L_0F29;
    case 0x0F2C: goto L_0F2C;
    case 0x0F2F: goto L_0F2F;
    case 0x0F32: goto L_0F32;
    case 0x0F35: goto L_0F35;
    case 0x0F39: goto L_0F39;
    case 0x0F3B: goto L_0F3B;
    case 0x0F3E: goto L_0F3E;
    case 0x0F40: goto L_0F40;
    case 0x0F44: goto L_0F44;
    case 0x0F46: goto L_0F46;
    case 0x0F48: goto L_0F48;
    case 0x0F4A: goto L_0F4A;
    case 0x0F4E: goto L_0F4E;
    case 0x0F52: goto L_0F52;
    case 0x0F56: goto L_0F56;
    case 0x0F58: goto L_0F58;
    case 0x0F59: goto L_0F59;
    case 0x0F5B: goto L_0F5B;
    case 0x0F5F: goto L_0F5F;
    case 0x0F61: goto L_0F61;
    case 0x0F64: goto L_0F64;
    case 0x0F67: goto L_0F67;
    case 0x0F6A: goto L_0F6A;
    case 0x0F6D: goto L_0F6D;
    case 0x0F71: goto L_0F71;
    case 0x0F73: goto L_0F73;
    case 0x0F76: goto L_0F76;
    case 0x0FC8: goto L_0FC8;
    case 0x0FCB: goto L_0FCB;
    case 0x0FCC: goto L_0FCC;
    case 0x0FCD: goto L_0FCD;
    case 0x0FCE: goto L_0FCE;
    case 0x0FD1: goto L_0FD1;
    case 0x0FD4: goto L_0FD4;
    case 0x0FD8: goto L_0FD8;
    case 0x0FDB: goto L_0FDB;
    case 0x0FDE: goto L_0FDE;
    case 0x0FE0: goto L_0FE0;
    case 0x0FE2: goto L_0FE2;
    case 0x0FE4: goto L_0FE4;
    case 0x0FE5: goto L_0FE5;
    case 0x0FE8: goto L_0FE8;
    case 0x0FEB: goto L_0FEB;
    case 0x0FED: goto L_0FED;
    case 0x0FF1: goto L_0FF1;
    case 0x0FF3: goto L_0FF3;
    case 0x0FF5: goto L_0FF5;
    case 0x0FF9: goto L_0FF9;
    case 0x0FFB: goto L_0FFB;
    case 0x0FFE: goto L_0FFE;
    case 0x1002: goto L_1002;
    case 0x1004: goto L_1004;
    case 0x1005: goto L_1005;
    case 0x1007: goto L_1007;
    case 0x1009: goto L_1009;
    case 0x100B: goto L_100B;
    case 0x100D: goto L_100D;
    case 0x100E: goto L_100E;
    case 0x1010: goto L_1010;
    case 0x1012: goto L_1012;
    case 0x1016: goto L_1016;
    case 0x1018: goto L_1018;
    case 0x101A: goto L_101A;
    case 0x101B: goto L_101B;
    case 0x101C: goto L_101C;
    case 0x101F: goto L_101F;
    case 0x1021: goto L_1021;
    case 0x1022: goto L_1022;
    case 0x1025: goto L_1025;
    case 0x1026: goto L_1026;
    case 0x1027: goto L_1027;
    case 0x1028: goto L_1028;
    case 0x1029: goto L_1029;
    case 0x102B: goto L_102B;
    case 0x102D: goto L_102D;
    case 0x102E: goto L_102E;
    case 0x102F: goto L_102F;
    case 0x1032: goto L_1032;
    case 0x1034: goto L_1034;
    case 0x1035: goto L_1035;
    case 0x1038: goto L_1038;
    case 0x1039: goto L_1039;
    case 0x103A: goto L_103A;
    case 0x103B: goto L_103B;
    case 0x103C: goto L_103C;
    case 0x103E: goto L_103E;
    case 0x1041: goto L_1041;
    case 0x1043: goto L_1043;
    case 0x1045: goto L_1045;
    case 0x1049: goto L_1049;
    case 0x104C: goto L_104C;
    case 0x104F: goto L_104F;
    case 0x1051: goto L_1051;
    case 0x1053: goto L_1053;
    case 0x1055: goto L_1055;
    case 0x1056: goto L_1056;
    case 0x1059: goto L_1059;
    case 0x105C: goto L_105C;
    case 0x105E: goto L_105E;
    case 0x1062: goto L_1062;
    case 0x1064: goto L_1064;
    case 0x1066: goto L_1066;
    case 0x106A: goto L_106A;
    case 0x106C: goto L_106C;
    case 0x106F: goto L_106F;
    case 0x1072: goto L_1072;
    case 0x1074: goto L_1074;
    case 0x1076: goto L_1076;
    case 0x1078: goto L_1078;
    case 0x1079: goto L_1079;
    case 0x107B: goto L_107B;
    case 0x107D: goto L_107D;
    case 0x107E: goto L_107E;
    case 0x1081: goto L_1081;
    case 0x1083: goto L_1083;
    case 0x1085: goto L_1085;
    case 0x1087: goto L_1087;
    case 0x1089: goto L_1089;
    case 0x108B: goto L_108B;
    case 0x108D: goto L_108D;
    case 0x108F: goto L_108F;
    case 0x1091: goto L_1091;
    case 0x1092: goto L_1092;
    case 0x1095: goto L_1095;
    case 0x1098: goto L_1098;
    case 0x109A: goto L_109A;
    case 0x109C: goto L_109C;
    case 0x109F: goto L_109F;
    case 0x10A1: goto L_10A1;
    case 0x10A3: goto L_10A3;
    case 0x10A4: goto L_10A4;
    case 0x10A5: goto L_10A5;
    case 0x10A7: goto L_10A7;
    case 0x10AA: goto L_10AA;
    case 0x10AB: goto L_10AB;
    case 0x10AC: goto L_10AC;
    case 0x10AF: goto L_10AF;
    case 0x10B0: goto L_10B0;
    case 0x10B3: goto L_10B3;
    case 0x10B6: goto L_10B6;
    case 0x10B7: goto L_10B7;
    case 0x10BA: goto L_10BA;
    case 0x10BD: goto L_10BD;
    case 0x10BE: goto L_10BE;
    case 0x10C2: goto L_10C2;
    case 0x10C5: goto L_10C5;
    case 0x10C6: goto L_10C6;
    case 0x10C7: goto L_10C7;
    case 0x10C9: goto L_10C9;
    case 0x10CB: goto L_10CB;
    case 0x10CD: goto L_10CD;
    case 0x10CF: goto L_10CF;
    case 0x10D1: goto L_10D1;
    case 0x10D4: goto L_10D4;
    case 0x10D6: goto L_10D6;
    case 0x10D8: goto L_10D8;
    case 0x10DB: goto L_10DB;
    case 0x10DD: goto L_10DD;
    case 0x10E0: goto L_10E0;
    case 0x10E2: goto L_10E2;
    case 0x10E4: goto L_10E4;
    case 0x10E6: goto L_10E6;
    case 0x10E8: goto L_10E8;
    case 0x10EA: goto L_10EA;
    case 0x10EC: goto L_10EC;
    case 0x10EE: goto L_10EE;
    case 0x10F0: goto L_10F0;
    case 0x10F2: goto L_10F2;
    case 0x10F4: goto L_10F4;
    case 0x10F6: goto L_10F6;
    case 0x10F8: goto L_10F8;
    case 0x10FA: goto L_10FA;
    case 0x10FC: goto L_10FC;
    case 0x10FE: goto L_10FE;
    case 0x1102: goto L_1102;
    case 0x1104: goto L_1104;
    case 0x1106: goto L_1106;
    case 0x1108: goto L_1108;
    case 0x110A: goto L_110A;
    case 0x110D: goto L_110D;
    case 0x1111: goto L_1111;
    case 0x1112: goto L_1112;
    case 0x1113: goto L_1113;
    case 0x1115: goto L_1115;
    case 0x1117: goto L_1117;
    case 0x111A: goto L_111A;
    case 0x111D: goto L_111D;
    case 0x1120: goto L_1120;
    case 0x1121: goto L_1121;
    case 0x1124: goto L_1124;
    case 0x1127: goto L_1127;
    case 0x1128: goto L_1128;
    case 0x112B: goto L_112B;
    case 0x112E: goto L_112E;
    case 0x1131: goto L_1131;
    case 0x1133: goto L_1133;
    case 0x1135: goto L_1135;
    case 0x1137: goto L_1137;
    case 0x1139: goto L_1139;
    case 0x113C: goto L_113C;
    case 0x113D: goto L_113D;
    case 0x113E: goto L_113E;
    case 0x1141: goto L_1141;
    case 0x1142: goto L_1142;
    case 0x1143: goto L_1143;
    case 0x1145: goto L_1145;
    case 0x1147: goto L_1147;
    case 0x1148: goto L_1148;
    case 0x1149: goto L_1149;
    case 0x114A: goto L_114A;
    case 0x114B: goto L_114B;
    case 0x114C: goto L_114C;
    case 0x114D: goto L_114D;
    case 0x114E: goto L_114E;
    case 0x114F: goto L_114F;
    case 0x1152: goto L_1152;
    case 0x1153: goto L_1153;
    case 0x1156: goto L_1156;
    case 0x1159: goto L_1159;
    case 0x115B: goto L_115B;
    case 0x115E: goto L_115E;
    case 0x1160: goto L_1160;
    case 0x1162: goto L_1162;
    case 0x1163: goto L_1163;
    case 0x1164: goto L_1164;
    case 0x1166: goto L_1166;
    case 0x1168: goto L_1168;
    case 0x1208: goto L_1208;
    case 0x120B: goto L_120B;
    case 0x120E: goto L_120E;
    case 0x1211: goto L_1211;
    case 0x1214: goto L_1214;
    case 0x1216: goto L_1216;
    case 0x1219: goto L_1219;
    case 0x121D: goto L_121D;
    case 0x1220: goto L_1220;
    case 0x1223: goto L_1223;
    case 0x1226: goto L_1226;
    case 0x1227: goto L_1227;
    case 0x1229: goto L_1229;
    case 0x122C: goto L_122C;
    case 0x122E: goto L_122E;
    case 0x1231: goto L_1231;
    case 0x1233: goto L_1233;
    case 0x1236: goto L_1236;
    case 0x1238: goto L_1238;
    case 0x123B: goto L_123B;
    case 0x123C: goto L_123C;
    case 0x1240: goto L_1240;
    case 0x1243: goto L_1243;
    case 0x1245: goto L_1245;
    case 0x1249: goto L_1249;
    case 0x124C: goto L_124C;
    case 0x124E: goto L_124E;
    case 0x124F: goto L_124F;
    case 0x1252: goto L_1252;
    case 0x1254: goto L_1254;
    case 0x1255: goto L_1255;
    case 0x1259: goto L_1259;
    case 0x125B: goto L_125B;
    case 0x125D: goto L_125D;
    case 0x1260: goto L_1260;
    case 0x1264: goto L_1264;
    case 0x1266: goto L_1266;
    case 0x1269: goto L_1269;
    case 0x126A: goto L_126A;
    case 0x126C: goto L_126C;
    case 0x1270: goto L_1270;
    case 0x1272: goto L_1272;
    case 0x1273: goto L_1273;
    case 0x1275: goto L_1275;
    case 0x1278: goto L_1278;
    case 0x127A: goto L_127A;
    case 0x127C: goto L_127C;
    case 0x127E: goto L_127E;
    case 0x1280: goto L_1280;
    case 0x1282: goto L_1282;
    case 0x1284: goto L_1284;
    case 0x1286: goto L_1286;
    case 0x1288: goto L_1288;
    case 0x128B: goto L_128B;
    case 0x128E: goto L_128E;
    case 0x1290: goto L_1290;
    case 0x1292: goto L_1292;
    case 0x1295: goto L_1295;
    case 0x1297: goto L_1297;
    case 0x129A: goto L_129A;
    case 0x129C: goto L_129C;
    case 0x129E: goto L_129E;
    case 0x12A0: goto L_12A0;
    case 0x12A3: goto L_12A3;
    case 0x12A6: goto L_12A6;
    case 0x12A8: goto L_12A8;
    case 0x12A9: goto L_12A9;
    case 0x12AC: goto L_12AC;
    case 0x12AD: goto L_12AD;
    case 0x12B0: goto L_12B0;
    case 0x12B2: goto L_12B2;
    case 0x12B3: goto L_12B3;
    case 0x12B4: goto L_12B4;
    case 0x12B8: goto L_12B8;
    case 0x12B9: goto L_12B9;
    case 0x12BA: goto L_12BA;
    case 0x12BB: goto L_12BB;
    case 0x12BE: goto L_12BE;
    case 0x12C0: goto L_12C0;
    case 0x12C3: goto L_12C3;
    case 0x12C6: goto L_12C6;
    case 0x12C9: goto L_12C9;
    case 0x12CC: goto L_12CC;
    case 0x12CF: goto L_12CF;
    case 0x12D1: goto L_12D1;
    case 0x12D3: goto L_12D3;
    case 0x12D5: goto L_12D5;
    case 0x12D7: goto L_12D7;
    case 0x12DA: goto L_12DA;
    case 0x12DD: goto L_12DD;
    case 0x12DF: goto L_12DF;
    case 0x12E1: goto L_12E1;
    case 0x12E3: goto L_12E3;
    case 0x12E5: goto L_12E5;
    case 0x12E8: goto L_12E8;
    case 0x12EB: goto L_12EB;
    case 0x12EE: goto L_12EE;
    case 0x12F1: goto L_12F1;
    case 0x12F4: goto L_12F4;
    case 0x12F8: goto L_12F8;
    case 0x12F9: goto L_12F9;
    case 0x12FD: goto L_12FD;
    case 0x1300: goto L_1300;
    case 0x1302: goto L_1302;
    case 0x1303: goto L_1303;
    case 0x1305: goto L_1305;
    case 0x1307: goto L_1307;
    case 0x1309: goto L_1309;
    case 0x130C: goto L_130C;
    case 0x130D: goto L_130D;
    case 0x130F: goto L_130F;
    case 0x1311: goto L_1311;
    case 0x1313: goto L_1313;
    case 0x1317: goto L_1317;
    case 0x1318: goto L_1318;
    case 0x131C: goto L_131C;
    case 0x131E: goto L_131E;
    case 0x1322: goto L_1322;
    case 0x1325: goto L_1325;
    case 0x1326: goto L_1326;
    case 0x1329: goto L_1329;
    case 0x132C: goto L_132C;
    case 0x132E: goto L_132E;
    case 0x132F: goto L_132F;
    case 0x1331: goto L_1331;
    case 0x1333: goto L_1333;
    case 0x1335: goto L_1335;
    case 0x1336: goto L_1336;
    case 0x1338: goto L_1338;
    case 0x133B: goto L_133B;
    case 0x133E: goto L_133E;
    case 0x1340: goto L_1340;
    case 0x1342: goto L_1342;
    case 0x1344: goto L_1344;
    case 0x1346: goto L_1346;
    case 0x1347: goto L_1347;
    case 0x1349: goto L_1349;
    case 0x134B: goto L_134B;
    case 0x134D: goto L_134D;
    case 0x134E: goto L_134E;
    case 0x1350: goto L_1350;
    case 0x1352: goto L_1352;
    case 0x1355: goto L_1355;
    case 0x1358: goto L_1358;
    case 0x135C: goto L_135C;
    case 0x135D: goto L_135D;
    case 0x135E: goto L_135E;
    case 0x1360: goto L_1360;
    case 0x1363: goto L_1363;
    case 0x1365: goto L_1365;
    case 0x1366: goto L_1366;
    case 0x1369: goto L_1369;
    case 0x136A: goto L_136A;
    case 0x136B: goto L_136B;
    case 0x136D: goto L_136D;
    case 0x136F: goto L_136F;
    case 0x1370: goto L_1370;
    case 0x1373: goto L_1373;
    case 0x1375: goto L_1375;
    case 0x1376: goto L_1376;
    case 0x1379: goto L_1379;
    case 0x137A: goto L_137A;
    case 0x137C: goto L_137C;
    case 0x137E: goto L_137E;
    case 0x137F: goto L_137F;
    case 0x1382: goto L_1382;
    case 0x1384: goto L_1384;
    case 0x1386: goto L_1386;
    case 0x1388: goto L_1388;
    case 0x138A: goto L_138A;
    case 0x138B: goto L_138B;
    case 0x138C: goto L_138C;
    case 0x138E: goto L_138E;
    case 0x138F: goto L_138F;
    case 0x1392: goto L_1392;
    case 0x1394: goto L_1394;
    case 0x1396: goto L_1396;
    case 0x1398: goto L_1398;
    case 0x1399: goto L_1399;
    case 0x139A: goto L_139A;
    case 0x139C: goto L_139C;
    case 0x139D: goto L_139D;
    case 0x139F: goto L_139F;
    case 0x13A0: goto L_13A0;
    case 0x13A2: goto L_13A2;
    case 0x13A3: goto L_13A3;
    case 0x13A4: goto L_13A4;
    case 0x13A5: goto L_13A5;
    case 0x13A6: goto L_13A6;
    case 0x13AA: goto L_13AA;
    case 0x13AC: goto L_13AC;
    case 0x13B0: goto L_13B0;
    case 0x13B2: goto L_13B2;
    case 0x13B6: goto L_13B6;
    case 0x13B9: goto L_13B9;
    case 0x13BD: goto L_13BD;
    case 0x13C0: goto L_13C0;
    case 0x13C1: goto L_13C1;
    case 0x13C4: goto L_13C4;
    case 0x13C7: goto L_13C7;
    case 0x13C8: goto L_13C8;
    case 0x13C9: goto L_13C9;
    case 0x13CD: goto L_13CD;
    case 0x13CE: goto L_13CE;
    case 0x13D0: goto L_13D0;
    case 0x13D3: goto L_13D3;
    case 0x13D6: goto L_13D6;
    case 0x13D9: goto L_13D9;
    case 0x13DC: goto L_13DC;
    case 0x13DE: goto L_13DE;
    case 0x13E1: goto L_13E1;
    case 0x13E4: goto L_13E4;
    case 0x13E7: goto L_13E7;
    case 0x13E9: goto L_13E9;
    case 0x13EB: goto L_13EB;
    case 0x13ED: goto L_13ED;
    case 0x13EE: goto L_13EE;
    case 0x13F1: goto L_13F1;
    case 0x13F4: goto L_13F4;
    case 0x13F6: goto L_13F6;
    case 0x13F9: goto L_13F9;
    case 0x13FB: goto L_13FB;
    case 0x13FE: goto L_13FE;
    case 0x1401: goto L_1401;
    case 0x1403: goto L_1403;
    case 0x1405: goto L_1405;
    case 0x1407: goto L_1407;
    case 0x1409: goto L_1409;
    case 0x140B: goto L_140B;
    case 0x140E: goto L_140E;
    case 0x1411: goto L_1411;
    case 0x1413: goto L_1413;
    case 0x1416: goto L_1416;
    case 0x1418: goto L_1418;
    case 0x141B: goto L_141B;
    case 0x141C: goto L_141C;
    case 0x141E: goto L_141E;
    case 0x141F: goto L_141F;
    case 0x1422: goto L_1422;
    case 0x1431: goto L_1431;
    case 0x1432: goto L_1432;
    case 0x1433: goto L_1433;
    case 0x1434: goto L_1434;
    case 0x1436: goto L_1436;
    case 0x1438: goto L_1438;
    case 0x143C: goto L_143C;
    case 0x143F: goto L_143F;
    case 0x1441: goto L_1441;
    case 0x1445: goto L_1445;
    case 0x1448: goto L_1448;
    case 0x144B: goto L_144B;
    case 0x144D: goto L_144D;
    case 0x144E: goto L_144E;
    case 0x1450: goto L_1450;
    case 0x1452: goto L_1452;
    case 0x1454: goto L_1454;
    case 0x1458: goto L_1458;
    case 0x1459: goto L_1459;
    case 0x145D: goto L_145D;
    case 0x145F: goto L_145F;
    case 0x1463: goto L_1463;
    case 0x1466: goto L_1466;
    case 0x1467: goto L_1467;
    case 0x1468: goto L_1468;
    case 0x146B: goto L_146B;
    case 0x146C: goto L_146C;
    case 0x146E: goto L_146E;
    case 0x1470: goto L_1470;
    case 0x1472: goto L_1472;
    case 0x1473: goto L_1473;
    case 0x1477: goto L_1477;
    case 0x1479: goto L_1479;
    case 0x147B: goto L_147B;
    case 0x147E: goto L_147E;
    case 0x1482: goto L_1482;
    case 0x1485: goto L_1485;
    case 0x1489: goto L_1489;
    case 0x148B: goto L_148B;
    case 0x148E: goto L_148E;
    case 0x148F: goto L_148F;
    case 0x1493: goto L_1493;
    case 0x1495: goto L_1495;
    case 0x1497: goto L_1497;
    case 0x149A: goto L_149A;
    case 0x149C: goto L_149C;
    case 0x149D: goto L_149D;
    case 0x149E: goto L_149E;
    case 0x149F: goto L_149F;
    case 0x14A2: goto L_14A2;
    case 0x14A4: goto L_14A4;
    case 0x14A5: goto L_14A5;
    case 0x14A7: goto L_14A7;
    case 0x14AB: goto L_14AB;
    case 0x14AD: goto L_14AD;
    case 0x14AE: goto L_14AE;
    case 0x14B1: goto L_14B1;
    case 0x14B2: goto L_14B2;
    case 0x14B5: goto L_14B5;
    case 0x14B7: goto L_14B7;
    case 0x14B8: goto L_14B8;
    case 0x14BA: goto L_14BA;
    case 0x14BC: goto L_14BC;
    case 0x14BE: goto L_14BE;
    case 0x14C0: goto L_14C0;
    case 0x14C1: goto L_14C1;
    case 0x14C4: goto L_14C4;
    case 0x14C6: goto L_14C6;
    case 0x14C8: goto L_14C8;
    case 0x14CA: goto L_14CA;
    case 0x14CE: goto L_14CE;
    case 0x14D0: goto L_14D0;
    case 0x14D1: goto L_14D1;
    case 0x14D4: goto L_14D4;
    case 0x14D5: goto L_14D5;
    case 0x14D8: goto L_14D8;
    case 0x14D9: goto L_14D9;
    case 0x14DC: goto L_14DC;
    case 0x14DE: goto L_14DE;
    case 0x14E1: goto L_14E1;
    case 0x14E3: goto L_14E3;
    case 0x14E4: goto L_14E4;
    case 0x14E5: goto L_14E5;
    case 0x14E6: goto L_14E6;
    case 0x14E9: goto L_14E9;
    case 0x14EB: goto L_14EB;
    case 0x14EE: goto L_14EE;
    case 0x14F1: goto L_14F1;
    case 0x14F5: goto L_14F5;
    case 0x14F7: goto L_14F7;
    case 0x14FB: goto L_14FB;
    case 0x14FD: goto L_14FD;
    case 0x14FF: goto L_14FF;
    case 0x1500: goto L_1500;
    case 0x1501: goto L_1501;
    case 0x1504: goto L_1504;
    case 0x1506: goto L_1506;
    case 0x1507: goto L_1507;
    case 0x150A: goto L_150A;
    case 0x150B: goto L_150B;
    case 0x150C: goto L_150C;
    case 0x150D: goto L_150D;
    case 0x150E: goto L_150E;
    case 0x1510: goto L_1510;
    case 0x1512: goto L_1512;
    case 0x1513: goto L_1513;
    case 0x1514: goto L_1514;
    case 0x1517: goto L_1517;
    case 0x1519: goto L_1519;
    case 0x151A: goto L_151A;
    case 0x151D: goto L_151D;
    case 0x151E: goto L_151E;
    case 0x151F: goto L_151F;
    case 0x1520: goto L_1520;
    case 0x1521: goto L_1521;
    case 0x1524: goto L_1524;
    case 0x1528: goto L_1528;
    case 0x152B: goto L_152B;
    case 0x152F: goto L_152F;
    case 0x1531: goto L_1531;
    case 0x1535: goto L_1535;
    case 0x1538: goto L_1538;
    case 0x153B: goto L_153B;
    case 0x153F: goto L_153F;
    case 0x1541: goto L_1541;
    case 0x1545: goto L_1545;
    case 0x1548: goto L_1548;
    case 0x154B: goto L_154B;
    case 0x154F: goto L_154F;
    case 0x1551: goto L_1551;
    case 0x1555: goto L_1555;
    case 0x1558: goto L_1558;
    case 0x155B: goto L_155B;
    case 0x155F: goto L_155F;
    case 0x1561: goto L_1561;
    case 0x1565: goto L_1565;
    case 0x1568: goto L_1568;
    case 0x156B: goto L_156B;
    case 0x156F: goto L_156F;
    case 0x1571: goto L_1571;
    case 0x1575: goto L_1575;
    case 0x1578: goto L_1578;
    case 0x157B: goto L_157B;
    case 0x157F: goto L_157F;
    case 0x1581: goto L_1581;
    case 0x1585: goto L_1585;
    case 0x1588: goto L_1588;
    case 0x158B: goto L_158B;
    case 0x158F: goto L_158F;
    case 0x1591: goto L_1591;
    case 0x1595: goto L_1595;
    case 0x1598: goto L_1598;
    case 0x159B: goto L_159B;
    case 0x159F: goto L_159F;
    case 0x15A1: goto L_15A1;
    case 0x15A5: goto L_15A5;
    case 0x15A8: goto L_15A8;
    case 0x15AB: goto L_15AB;
    case 0x15AD: goto L_15AD;
    case 0x15AF: goto L_15AF;
    case 0x15B1: goto L_15B1;
    case 0x15B3: goto L_15B3;
    case 0x15B4: goto L_15B4;
    case 0x15B5: goto L_15B5;
    case 0x15B9: goto L_15B9;
    case 0x15BA: goto L_15BA;
    case 0x15BE: goto L_15BE;
    case 0x15C0: goto L_15C0;
    case 0x15C4: goto L_15C4;
    case 0x15C7: goto L_15C7;
    case 0x15D2: goto L_15D2;
    case 0x15D3: goto L_15D3;
    case 0x15D4: goto L_15D4;
    case 0x15D5: goto L_15D5;
    case 0x15D6: goto L_15D6;
    case 0x15D8: goto L_15D8;
    case 0x15DA: goto L_15DA;
    case 0x15DC: goto L_15DC;
    case 0x15DD: goto L_15DD;
    case 0x15DE: goto L_15DE;
    case 0x15DF: goto L_15DF;
    case 0x15E0: goto L_15E0;
    case 0x15E1: goto L_15E1;
    case 0x15E2: goto L_15E2;
    case 0x15E5: goto L_15E5;
    case 0x15E8: goto L_15E8;
    case 0x15EA: goto L_15EA;
    case 0x15EB: goto L_15EB;
    case 0x15EE: goto L_15EE;
    case 0x15F0: goto L_15F0;
    case 0x15F3: goto L_15F3;
    case 0x15F4: goto L_15F4;
    case 0x15F7: goto L_15F7;
    case 0x15F9: goto L_15F9;
    case 0x15FC: goto L_15FC;
    case 0x15FD: goto L_15FD;
    case 0x15FF: goto L_15FF;
    case 0x1600: goto L_1600;
    case 0x1602: goto L_1602;
    case 0x1605: goto L_1605;
    case 0x1608: goto L_1608;
    case 0x1609: goto L_1609;
    case 0x160A: goto L_160A;
    case 0x160B: goto L_160B;
    case 0x160D: goto L_160D;
    case 0x160E: goto L_160E;
    case 0x160F: goto L_160F;
    case 0x1610: goto L_1610;
    case 0x1612: goto L_1612;
    case 0x1613: goto L_1613;
    case 0x1616: goto L_1616;
    case 0x1619: goto L_1619;
    case 0x161A: goto L_161A;
    case 0x161B: goto L_161B;
    case 0x165B: goto L_165B;
    case 0x165D: goto L_165D;
    case 0x1660: goto L_1660;
    case 0x1661: goto L_1661;
    case 0x1664: goto L_1664;
    case 0x1667: goto L_1667;
    case 0x1668: goto L_1668;
    case 0x1669: goto L_1669;
    case 0x166B: goto L_166B;
    case 0x166D: goto L_166D;
    case 0x1671: goto L_1671;
    case 0x1673: goto L_1673;
    case 0x1675: goto L_1675;
    case 0x1676: goto L_1676;
    case 0x1679: goto L_1679;
    case 0x167A: goto L_167A;
    case 0x167E: goto L_167E;
    case 0x167F: goto L_167F;
    case 0x1680: goto L_1680;
    case 0x1681: goto L_1681;
    case 0x1682: goto L_1682;
    case 0x1683: goto L_1683;
    case 0x1684: goto L_1684;
    case 0x1685: goto L_1685;
    case 0x1686: goto L_1686;
    case 0x1687: goto L_1687;
    case 0x1689: goto L_1689;
    case 0x168C: goto L_168C;
    case 0x1690: goto L_1690;
    case 0x1691: goto L_1691;
    case 0x1692: goto L_1692;
    case 0x1695: goto L_1695;
    case 0x1696: goto L_1696;
    case 0x1699: goto L_1699;
    case 0x169C: goto L_169C;
    case 0x169D: goto L_169D;
    case 0x16A0: goto L_16A0;
    case 0x16A4: goto L_16A4;
    case 0x16A8: goto L_16A8;
    case 0x16AB: goto L_16AB;
    case 0x16AE: goto L_16AE;
    case 0x16B0: goto L_16B0;
    case 0x16B2: goto L_16B2;
    case 0x16B4: goto L_16B4;
    case 0x16B6: goto L_16B6;
    case 0x16B8: goto L_16B8;
    case 0x16BA: goto L_16BA;
    case 0x16BE: goto L_16BE;
    case 0x16BF: goto L_16BF;
    case 0x16C3: goto L_16C3;
    case 0x16C5: goto L_16C5;
    case 0x16C9: goto L_16C9;
    case 0x16CC: goto L_16CC;
    case 0x16CD: goto L_16CD;
    case 0x16D0: goto L_16D0;
    case 0x16D1: goto L_16D1;
    case 0x16D5: goto L_16D5;
    case 0x16D9: goto L_16D9;
    case 0x16DC: goto L_16DC;
    case 0x16DF: goto L_16DF;
    case 0x16E1: goto L_16E1;
    case 0x16E3: goto L_16E3;
    case 0x16E5: goto L_16E5;
    case 0x16E9: goto L_16E9;
    case 0x16EA: goto L_16EA;
    case 0x16EC: goto L_16EC;
    case 0x16EE: goto L_16EE;
    case 0x16F2: goto L_16F2;
    case 0x16F3: goto L_16F3;
    case 0x16F7: goto L_16F7;
    case 0x16FB: goto L_16FB;
    case 0x16FE: goto L_16FE;
    case 0x1701: goto L_1701;
    case 0x1703: goto L_1703;
    case 0x1704: goto L_1704;
    case 0x1706: goto L_1706;
    case 0x170A: goto L_170A;
    case 0x170B: goto L_170B;
    case 0x170D: goto L_170D;
    case 0x170F: goto L_170F;
    case 0x1713: goto L_1713;
    case 0x1714: goto L_1714;
    case 0x1717: goto L_1717;
    case 0x1719: goto L_1719;
    case 0x171B: goto L_171B;
    case 0x171D: goto L_171D;
    case 0x171E: goto L_171E;
    case 0x1720: goto L_1720;
    case 0x1722: goto L_1722;
    case 0x1724: goto L_1724;
    case 0x1727: goto L_1727;
    case 0x172A: goto L_172A;
    case 0x172D: goto L_172D;
    case 0x1730: goto L_1730;
    case 0x1733: goto L_1733;
    case 0x1736: goto L_1736;
    case 0x1739: goto L_1739;
    case 0x173B: goto L_173B;
    case 0x173E: goto L_173E;
    case 0x1740: goto L_1740;
    case 0x1742: goto L_1742;
    case 0x1745: goto L_1745;
    case 0x1748: goto L_1748;
    case 0x1749: goto L_1749;
    case 0x174B: goto L_174B;
    case 0x174D: goto L_174D;
    case 0x1750: goto L_1750;
    case 0x1753: goto L_1753;
    case 0x1757: goto L_1757;
    case 0x175A: goto L_175A;
    case 0x175D: goto L_175D;
    case 0x175E: goto L_175E;
    case 0x1760: goto L_1760;
    case 0x1762: goto L_1762;
    case 0x1766: goto L_1766;
    case 0x1769: goto L_1769;
    case 0x176A: goto L_176A;
    case 0x176B: goto L_176B;
    case 0x176D: goto L_176D;
    case 0x1771: goto L_1771;
    case 0x1774: goto L_1774;
    case 0x1777: goto L_1777;
    case 0x1778: goto L_1778;
    case 0x177B: goto L_177B;
    case 0x177D: goto L_177D;
    case 0x177E: goto L_177E;
    case 0x1781: goto L_1781;
    case 0x1782: goto L_1782;
    case 0x1785: goto L_1785;
    case 0x1787: goto L_1787;
    case 0x178A: goto L_178A;
    case 0x178D: goto L_178D;
    case 0x178E: goto L_178E;
    case 0x1791: goto L_1791;
    case 0x1792: goto L_1792;
    case 0x1794: goto L_1794;
    case 0x17E2: goto L_17E2;
    case 0x17E4: goto L_17E4;
    case 0x17E6: goto L_17E6;
    case 0x17E9: goto L_17E9;
    case 0x17EC: goto L_17EC;
    case 0x17EE: goto L_17EE;
    case 0x17F0: goto L_17F0;
    case 0x17F3: goto L_17F3;
    case 0x17F6: goto L_17F6;
    case 0x17F8: goto L_17F8;
    case 0x17FA: goto L_17FA;
    case 0x17FC: goto L_17FC;
    case 0x17FE: goto L_17FE;
    case 0x1800: goto L_1800;
    case 0x1802: goto L_1802;
    case 0x1805: goto L_1805;
    case 0x1806: goto L_1806;
    case 0x1808: goto L_1808;
    case 0x1809: goto L_1809;
    case 0x180D: goto L_180D;
    case 0x180F: goto L_180F;
    case 0x1812: goto L_1812;
    case 0x1813: goto L_1813;
    case 0x1815: goto L_1815;
    case 0x1817: goto L_1817;
    case 0x1819: goto L_1819;
    case 0x181B: goto L_181B;
    case 0x181C: goto L_181C;
    case 0x181D: goto L_181D;
    case 0x181E: goto L_181E;
    case 0x1821: goto L_1821;
    case 0x1822: goto L_1822;
    case 0x1824: goto L_1824;
    case 0x1825: goto L_1825;
    case 0x1829: goto L_1829;
    case 0x182B: goto L_182B;
    case 0x182C: goto L_182C;
    case 0x182E: goto L_182E;
    case 0x1830: goto L_1830;
    case 0x1833: goto L_1833;
    case 0x1834: goto L_1834;
    case 0x1835: goto L_1835;
    case 0x1836: goto L_1836;
    case 0x1839: goto L_1839;
    case 0x183B: goto L_183B;
    case 0x183D: goto L_183D;
    case 0x183F: goto L_183F;
    case 0x1840: goto L_1840;
    case 0x1843: goto L_1843;
    case 0x1844: goto L_1844;
    case 0x1845: goto L_1845;
    case 0x1848: goto L_1848;
    case 0x184B: goto L_184B;
    case 0x184D: goto L_184D;
    case 0x184F: goto L_184F;
    case 0x1851: goto L_1851;
    case 0x1852: goto L_1852;
    case 0x1853: goto L_1853;
    case 0x1856: goto L_1856;
    case 0x185A: goto L_185A;
    case 0x185C: goto L_185C;
    case 0x185F: goto L_185F;
    case 0x1861: goto L_1861;
    case 0x1863: goto L_1863;
    case 0x1866: goto L_1866;
    case 0x1867: goto L_1867;
    case 0x1869: goto L_1869;
    case 0x186A: goto L_186A;
    case 0x186C: goto L_186C;
    case 0x186E: goto L_186E;
    case 0x1871: goto L_1871;
    case 0x1872: goto L_1872;
    case 0x1874: goto L_1874;
    case 0x1877: goto L_1877;
    case 0x1878: goto L_1878;
    case 0x187A: goto L_187A;
    case 0x187B: goto L_187B;
    case 0x187D: goto L_187D;
    case 0x187F: goto L_187F;
    case 0x1881: goto L_1881;
    case 0x1883: goto L_1883;
    case 0x1885: goto L_1885;
    case 0x1888: goto L_1888;
    case 0x1889: goto L_1889;
    default: z->fault=1; z->fault_pc=z->pc; z->fault_info=0xD15u; return;
    }
L_0000:
    CHK(0x0000u);
    z->t+=4; /* di */
    z->iff1=z->iff2=0;
    goto L_0001;
L_0001:
    CHK(0x0001u);
    z->t+=8; /* im 1 */
    z->im=1;
    goto L_0003;
L_0003:
    CHK(0x0003u);
    z->t+=10; /* ld sp,$1B20 */
    z->sp=(uint16_t)(0x1B20u);
    goto L_0006;
L_0004:
    CHK(0x0004u);
    z->t+=12; /* jr nz,$0021 */
    if(!(z->f&ZF_Z)) goto L_0021;
    z->t-=5;
    goto L_0006;
L_0006:
    CHK(0x0006u);
    z->t+=10; /* jp $08C3 */
    goto L_08C3;
L_0007:
    CHK(0x0007u);
    z->t+=10; /* jp $0008 */
    goto L_0008;
L_0008:
    CHK(0x0008u);
    z->t+=4; /* ex af,af' */
    {uint8_t t_=z->a;z->a=z->a_;z->a_=t_; t_=z->f;z->f=z->f_;z->f_=t_;}
    goto L_0009;
L_0009:
    CHK(0x0009u);
    z->t+=4; /* nop */
    goto L_000A;
L_000A:
    CHK(0x000Au);
    z->t+=4; /* nop */
    goto L_000B;
L_000B:
    CHK(0x000Bu);
    z->t+=4; /* nop */
    goto L_000C;
L_000C:
    CHK(0x000Cu);
    z->t+=4; /* nop */
    goto L_000D;
L_000D:
    CHK(0x000Du);
    z->t+=11; /* rst $38 */
    zt_z80_push(z,0x000Eu); goto L_0038;
L_000E:
    CHK(0x000Eu);
    z->t+=11; /* rst $38 */
    zt_z80_push(z,0x000Fu); goto L_0038;
L_000F:
    CHK(0x000Fu);
    z->t+=11; /* rst $38 */
    zt_z80_push(z,0x0010u); goto L_0038;
L_0010:
    CHK(0x0010u);
    z->t+=11; /* rst $38 */
    zt_z80_push(z,0x0011u); goto L_0038;
L_0011:
    CHK(0x0011u);
    z->t+=4; /* nop */
    goto L_0012;
L_0012:
    CHK(0x0012u);
    z->t+=4; /* nop */
    goto L_0013;
L_0013:
    CHK(0x0013u);
    z->t+=4; /* nop */
    goto L_0014;
L_0014:
    CHK(0x0014u);
    z->t+=4; /* nop */
    goto L_0015;
L_0015:
    CHK(0x0015u);
    z->t+=4; /* nop */
    goto L_0016;
L_0016:
    CHK(0x0016u);
    z->t+=4; /* nop */
    goto L_0017;
L_0017:
    CHK(0x0017u);
    z->t+=4; /* nop */
    goto L_0018;
L_0018:
    CHK(0x0018u);
    z->t+=4; /* nop */
    goto L_0019;
L_0019:
    CHK(0x0019u);
    z->t+=4; /* nop */
    goto L_001A;
L_001A:
    CHK(0x001Au);
    z->t+=4; /* nop */
    goto L_001B;
L_001B:
    CHK(0x001Bu);
    z->t+=4; /* nop */
    goto L_001C;
L_001C:
    CHK(0x001Cu);
    z->t+=4; /* nop */
    goto L_001D;
L_001D:
    CHK(0x001Du);
    z->t+=4; /* nop */
    goto L_001E;
L_001E:
    CHK(0x001Eu);
    z->t+=4; /* nop */
    goto L_001F;
L_001F:
    CHK(0x001Fu);
    z->t+=4; /* nop */
    goto L_0020;
L_0020:
    CHK(0x0020u);
    z->t+=4; /* nop */
    goto L_0021;
L_0021:
    CHK(0x0021u);
    z->t+=4; /* nop */
    goto L_0022;
L_0022:
    CHK(0x0022u);
    z->t+=4; /* nop */
    goto L_0023;
L_0023:
    CHK(0x0023u);
    z->t+=4; /* nop */
    goto L_0024;
L_0024:
    CHK(0x0024u);
    z->t+=4; /* nop */
    goto L_0025;
L_0025:
    CHK(0x0025u);
    z->t+=4; /* nop */
    goto L_0026;
L_0026:
    CHK(0x0026u);
    z->t+=4; /* nop */
    goto L_0027;
L_0027:
    CHK(0x0027u);
    z->t+=4; /* nop */
    goto L_0028;
L_0028:
    CHK(0x0028u);
    z->t+=4; /* nop */
    goto L_0029;
L_0029:
    CHK(0x0029u);
    z->t+=4; /* nop */
    goto L_002A;
L_002A:
    CHK(0x002Au);
    z->t+=4; /* nop */
    goto L_002B;
L_002B:
    CHK(0x002Bu);
    z->t+=4; /* nop */
    goto L_002C;
L_002C:
    CHK(0x002Cu);
    z->t+=4; /* nop */
    goto L_002D;
L_002D:
    CHK(0x002Du);
    z->t+=4; /* nop */
    goto L_002E;
L_002E:
    CHK(0x002Eu);
    z->t+=4; /* nop */
    goto L_002F;
L_002F:
    CHK(0x002Fu);
    z->t+=4; /* nop */
    goto L_0030;
L_0030:
    CHK(0x0030u);
    z->t+=4; /* nop */
    goto L_0031;
L_0031:
    CHK(0x0031u);
    z->t+=4; /* nop */
    goto L_0032;
L_0032:
    CHK(0x0032u);
    z->t+=4; /* nop */
    goto L_0033;
L_0033:
    CHK(0x0033u);
    z->t+=4; /* nop */
    goto L_0034;
L_0034:
    CHK(0x0034u);
    z->t+=4; /* nop */
    goto L_0035;
L_0035:
    CHK(0x0035u);
    z->t+=4; /* nop */
    goto L_0036;
L_0036:
    CHK(0x0036u);
    z->t+=4; /* nop */
    goto L_0037;
L_0037:
    CHK(0x0037u);
    z->t+=4; /* nop */
    goto L_0038;
L_0038:
    CHK(0x0038u);
    z->t+=20; /* ld ($003E),sp */
    zt_z80_wr16(z,0x003Eu,z->sp);
    goto L_003C;
L_003C:
    CHK(0x003Cu);
    z->t+=14; /* reti */
    z->iff1=z->iff2; z->pc=zt_z80_pop(z); goto dispatch;
L_0041:
    CHK(0x0041u);
    z->t+=4; /* di */
    z->iff1=z->iff2=0;
    goto L_0042;
L_0042:
    CHK(0x0042u);
    z->t+=11; /* push af */
    zt_z80_push(z,AF);
    goto L_0043;
L_0043:
    CHK(0x0043u);
    z->t+=11; /* push hl */
    zt_z80_push(z,HL);
    goto L_0044;
L_0044:
    CHK(0x0044u);
    z->t+=10; /* ld hl,$003F */
    {uint16_t v_=(uint16_t)(0x003Fu); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0047;
L_0047:
    CHK(0x0047u);
    z->t+=7; /* ld a,(hl) */
    z->a=(uint8_t)(zt_z80_rd(z,HL));
    goto L_0048;
L_0048:
    CHK(0x0048u);
    z->t+=4; /* or a */
    zt_z80_alu(z,6,z->a);
    goto L_0049;
L_0049:
    CHK(0x0049u);
    z->t+=12; /* jr z,$0062 */
    if((z->f&ZF_Z)) goto L_0062;
    z->t-=5;
    goto L_004B;
L_004B:
    CHK(0x004Bu);
    z->t+=10; /* ld (hl),$00 */
    zt_z80_wr(z,HL,(uint8_t)(0x00u));
    goto L_004D;
L_004D:
    CHK(0x004Du);
    z->t+=6; /* inc hl */
    {uint16_t v_=(uint16_t)(HL+1u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_004E;
L_004E:
    CHK(0x004Eu);
    z->t+=11; /* inc (hl) */
    {uint16_t a_=HL; zt_z80_wr(z,a_,zt_z80_inc8(z,zt_z80_rd(z,a_)));}
    goto L_004F;
L_004F:
    CHK(0x004Fu);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x0052u); goto L_02B7;
L_0052:
    CHK(0x0052u);
    z->t+=11; /* push de */
    zt_z80_push(z,DE);
    goto L_0053;
L_0053:
    CHK(0x0053u);
    z->t+=16; /* ld hl,($08C0) */
    {uint16_t v_=(uint16_t)(zt_z80_rd16(z,0x08C0u)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0056;
L_0056:
    CHK(0x0056u);
    z->t+=20; /* ld de,($08BE) */
    {uint16_t v_=(uint16_t)(zt_z80_rd16(z,0x08BEu)); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_005A;
L_005A:
    CHK(0x005Au);
    z->t+=11; /* add hl,de */
    {uint16_t v_=(uint16_t)(zt_z80_add16(z,HL,DE)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_005B;
L_005B:
    CHK(0x005Bu);
    z->t+=16; /* ld ($08C0),hl */
    zt_z80_wr16(z,0x08C0u,HL);
    goto L_005E;
L_005E:
    CHK(0x005Eu);
    z->t+=10; /* pop de */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_005F;
L_005F:
    CHK(0x005Fu);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x0062u); goto L_02B7;
L_0062:
    CHK(0x0062u);
    z->t+=10; /* pop hl */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0063;
L_0063:
    CHK(0x0063u);
    z->t+=10; /* pop af */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->a=(uint8_t)(v_>>8); z->f=(uint8_t)v_;}
    goto L_0064;
L_0064:
    CHK(0x0064u);
    z->t+=4; /* ei */
    z->iff1=z->iff2=1; z->ei_delay=1;
    goto L_0065;
L_0065:
    CHK(0x0065u);
    z->t+=10; /* ret */
    z->pc=zt_z80_pop(z); goto dispatch;
L_0066:
    CHK(0x0066u);
    z->t+=14; /* ld iy,$0009 */
    z->iy=(uint16_t)(0x0009u);
    goto L_006A;
L_006A:
    CHK(0x006Au);
    z->t+=10; /* ld hl,$7F11 */
    {uint16_t v_=(uint16_t)(0x7F11u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_006D;
L_006D:
    CHK(0x006Du);
    z->t+=7; /* ld d,$80 */
    z->d=(uint8_t)(0x80u);
    goto L_006F;
L_006F:
    CHK(0x006Fu);
    z->t+=7; /* ld e,$04 */
    z->e=(uint8_t)(0x04u);
    goto L_0071;
L_0071:
    CHK(0x0071u);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x0074u); goto L_02B7;
L_0074:
    CHK(0x0074u);
    z->t+=19; /* ld c,(iy+0) */
    z->c=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->iy+(0))));
    goto L_0077;
L_0077:
    CHK(0x0077u);
    z->t+=19; /* ld (iy+0),$00 */
    zt_z80_wr(z,(uint16_t)(z->iy+(0)),0x00u);
    goto L_007B;
L_007B:
    CHK(0x007Bu);
    z->t+=8; /* bit 2,c */
    zt_z80_bit(z,2,z->c);
    goto L_007D;
L_007D:
    CHK(0x007Du);
    z->t+=12; /* jr z,$0098 */
    if((z->f&ZF_Z)) goto L_0098;
    z->t-=5;
    goto L_007F;
L_007F:
    CHK(0x007Fu);
    z->t+=19; /* ld (iy+4),$FF */
    zt_z80_wr(z,(uint16_t)(z->iy+(4)),0xFFu);
    goto L_0083;
L_0083:
    CHK(0x0083u);
    z->t+=19; /* ld (iy+40),$01 */
    zt_z80_wr(z,(uint16_t)(z->iy+(40)),0x01u);
    goto L_0087;
L_0087:
    CHK(0x0087u);
    z->t+=19; /* ld (iy+24),$00 */
    zt_z80_wr(z,(uint16_t)(z->iy+(24)),0x00u);
    goto L_008B;
L_008B:
    CHK(0x008Bu);
    z->t+=7; /* ld a,$01 */
    z->a=(uint8_t)(0x01u);
    goto L_008D;
L_008D:
    CHK(0x008Du);
    z->t+=4; /* cp e */
    zt_z80_alu(z,7,z->e);
    goto L_008E;
L_008E:
    CHK(0x008Eu);
    z->t+=12; /* jr nz,$0098 */
    if(!(z->f&ZF_Z)) goto L_0098;
    z->t-=5;
    goto L_0090;
L_0090:
    CHK(0x0090u);
    z->t+=14; /* ld ix,$17CE */
    z->ix=(uint16_t)(0x17CEu);
    goto L_0094;
L_0094:
    CHK(0x0094u);
    z->t+=23; /* res 5,(ix+0) */
    {uint16_t a_=(uint16_t)(z->ix+(0)); uint8_t r_=(uint8_t)(zt_z80_rd(z,a_)&(uint8_t)~(1u<<5)); zt_z80_wr(z,a_,r_); }
    goto L_0098;
L_0098:
    CHK(0x0098u);
    z->t+=8; /* bit 1,c */
    zt_z80_bit(z,1,z->c);
    goto L_009A;
L_009A:
    CHK(0x009Au);
    z->t+=12; /* jr z,$00AB */
    if((z->f&ZF_Z)) goto L_00AB;
    z->t-=5;
    goto L_009C;
L_009C:
    CHK(0x009Cu);
    z->t+=19; /* ld a,(iy+24) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->iy+(24))));
    goto L_009F;
L_009F:
    CHK(0x009Fu);
    z->t+=7; /* cp $00 */
    zt_z80_alu(z,7,0x00u);
    goto L_00A1;
L_00A1:
    CHK(0x00A1u);
    z->t+=12; /* jr z,$00AB */
    if((z->f&ZF_Z)) goto L_00AB;
    z->t-=5;
    goto L_00A3;
L_00A3:
    CHK(0x00A3u);
    z->t+=19; /* ld (iy+40),$01 */
    zt_z80_wr(z,(uint16_t)(z->iy+(40)),0x01u);
    goto L_00A7;
L_00A7:
    CHK(0x00A7u);
    z->t+=19; /* ld (iy+24),$04 */
    zt_z80_wr(z,(uint16_t)(z->iy+(24)),0x04u);
    goto L_00AB;
L_00AB:
    CHK(0x00ABu);
    z->t+=8; /* bit 0,c */
    zt_z80_bit(z,0,z->c);
    goto L_00AD;
L_00AD:
    CHK(0x00ADu);
    z->t+=12; /* jr z,$00C9 */
    if((z->f&ZF_Z)) goto L_00C9;
    z->t-=5;
    goto L_00AF;
L_00AF:
    CHK(0x00AFu);
    z->t+=19; /* ld (iy+4),$FF */
    zt_z80_wr(z,(uint16_t)(z->iy+(4)),0xFFu);
    goto L_00B3;
L_00B3:
    CHK(0x00B3u);
    z->t+=19; /* ld a,(iy+28) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->iy+(28))));
    goto L_00B6;
L_00B6:
    CHK(0x00B6u);
    z->t+=4; /* or d */
    zt_z80_alu(z,6,z->d);
    goto L_00B7;
L_00B7:
    CHK(0x00B7u);
    z->t+=7; /* ld (hl),a */
    zt_z80_wr(z,HL,(uint8_t)(z->a));
    goto L_00B8;
L_00B8:
    CHK(0x00B8u);
    z->t+=7; /* ld a,$01 */
    z->a=(uint8_t)(0x01u);
    goto L_00BA;
L_00BA:
    CHK(0x00BAu);
    z->t+=4; /* cp e */
    zt_z80_alu(z,7,z->e);
    goto L_00BB;
L_00BB:
    CHK(0x00BBu);
    z->t+=12; /* jr z,$00C1 */
    if((z->f&ZF_Z)) goto L_00C1;
    z->t-=5;
    goto L_00BD;
L_00BD:
    CHK(0x00BDu);
    z->t+=19; /* ld a,(iy+32) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->iy+(32))));
    goto L_00C0;
L_00C0:
    CHK(0x00C0u);
    z->t+=7; /* ld (hl),a */
    zt_z80_wr(z,HL,(uint8_t)(z->a));
    goto L_00C1;
L_00C1:
    CHK(0x00C1u);
    z->t+=19; /* ld (iy+40),$01 */
    zt_z80_wr(z,(uint16_t)(z->iy+(40)),0x01u);
    goto L_00C5;
L_00C5:
    CHK(0x00C5u);
    z->t+=19; /* ld (iy+24),$01 */
    zt_z80_wr(z,(uint16_t)(z->iy+(24)),0x01u);
    goto L_00C9;
L_00C9:
    CHK(0x00C9u);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x00CCu); goto L_02B7;
L_00CC:
    CHK(0x00CCu);
    z->t+=19; /* ld a,(iy+24) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->iy+(24))));
    goto L_00CF;
L_00CF:
    CHK(0x00CFu);
    z->t+=7; /* cp $00 */
    zt_z80_alu(z,7,0x00u);
    goto L_00D1;
L_00D1:
    CHK(0x00D1u);
    z->t+=10; /* jp z,$015C */
    if((z->f&ZF_Z)) goto L_015C;
    goto L_00D4;
L_00D4:
    CHK(0x00D4u);
    z->t+=7; /* cp $01 */
    zt_z80_alu(z,7,0x01u);
    goto L_00D6;
L_00D6:
    CHK(0x00D6u);
    z->t+=12; /* jr nz,$00FE */
    if(!(z->f&ZF_Z)) goto L_00FE;
    z->t-=5;
    goto L_00D8;
L_00D8:
    CHK(0x00D8u);
    z->t+=19; /* ld (iy+40),$01 */
    zt_z80_wr(z,(uint16_t)(z->iy+(40)),0x01u);
    goto L_00DC;
L_00DC:
    CHK(0x00DCu);
    z->t+=19; /* ld a,(iy+4) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->iy+(4))));
    goto L_00DF;
L_00DF:
    CHK(0x00DFu);
    z->t+=19; /* ld b,(iy+36) */
    z->b=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->iy+(36))));
    goto L_00E2;
L_00E2:
    CHK(0x00E2u);
    z->t+=19; /* sub (iy+8) */
    zt_z80_alu(z,2,zt_z80_rd(z,(uint16_t)(z->iy+(8))));
    goto L_00E5;
L_00E5:
    CHK(0x00E5u);
    z->t+=12; /* jr c,$00F4 */
    if((z->f&ZF_C)) goto L_00F4;
    z->t-=5;
    goto L_00E7;
L_00E7:
    CHK(0x00E7u);
    z->t+=12; /* jr z,$00F4 */
    if((z->f&ZF_Z)) goto L_00F4;
    z->t-=5;
    goto L_00E9;
L_00E9:
    CHK(0x00E9u);
    z->t+=4; /* cp b */
    zt_z80_alu(z,7,z->b);
    goto L_00EA;
L_00EA:
    CHK(0x00EAu);
    z->t+=12; /* jr c,$00F4 */
    if((z->f&ZF_C)) goto L_00F4;
    z->t-=5;
    goto L_00EC;
L_00EC:
    CHK(0x00ECu);
    z->t+=12; /* jr z,$00F4 */
    if((z->f&ZF_Z)) goto L_00F4;
    z->t-=5;
    goto L_00EE;
L_00EE:
    CHK(0x00EEu);
    z->t+=19; /* ld (iy+4),a */
    zt_z80_wr(z,(uint16_t)(z->iy+(4)),z->a);
    goto L_00F1;
L_00F1:
    CHK(0x00F1u);
    z->t+=10; /* jp $015C */
    goto L_015C;
L_00F4:
    CHK(0x00F4u);
    z->t+=19; /* ld (iy+4),b */
    zt_z80_wr(z,(uint16_t)(z->iy+(4)),z->b);
    goto L_00F7;
L_00F7:
    CHK(0x00F7u);
    z->t+=19; /* ld (iy+24),$02 */
    zt_z80_wr(z,(uint16_t)(z->iy+(24)),0x02u);
    goto L_00FB;
L_00FB:
    CHK(0x00FBu);
    z->t+=10; /* jp $015C */
    goto L_015C;
L_00FE:
    CHK(0x00FEu);
    z->t+=7; /* cp $02 */
    zt_z80_alu(z,7,0x02u);
    goto L_0100;
L_0100:
    CHK(0x0100u);
    z->t+=10; /* jp nz,$0132 */
    if(!(z->f&ZF_Z)) goto L_0132;
    goto L_0103;
L_0103:
    CHK(0x0103u);
    z->t+=19; /* ld (iy+40),$01 */
    zt_z80_wr(z,(uint16_t)(z->iy+(40)),0x01u);
    goto L_0107;
L_0107:
    CHK(0x0107u);
    z->t+=19; /* ld a,(iy+4) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->iy+(4))));
    goto L_010A;
L_010A:
    CHK(0x010Au);
    z->t+=19; /* ld b,(iy+16) */
    z->b=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->iy+(16))));
    goto L_010D;
L_010D:
    CHK(0x010Du);
    z->t+=4; /* cp b */
    zt_z80_alu(z,7,z->b);
    goto L_010E;
L_010E:
    CHK(0x010Eu);
    z->t+=12; /* jr c,$011C */
    if((z->f&ZF_C)) goto L_011C;
    z->t-=5;
    goto L_0110;
L_0110:
    CHK(0x0110u);
    z->t+=12; /* jr z,$0129 */
    if((z->f&ZF_Z)) goto L_0129;
    z->t-=5;
    goto L_0112;
L_0112:
    CHK(0x0112u);
    z->t+=19; /* sub (iy+12) */
    zt_z80_alu(z,2,zt_z80_rd(z,(uint16_t)(z->iy+(12))));
    goto L_0115;
L_0115:
    CHK(0x0115u);
    z->t+=12; /* jr c,$0129 */
    if((z->f&ZF_C)) goto L_0129;
    z->t-=5;
    goto L_0117;
L_0117:
    CHK(0x0117u);
    z->t+=4; /* cp b */
    zt_z80_alu(z,7,z->b);
    goto L_0118;
L_0118:
    CHK(0x0118u);
    z->t+=12; /* jr c,$0129 */
    if((z->f&ZF_C)) goto L_0129;
    z->t-=5;
    goto L_011A;
L_011A:
    CHK(0x011Au);
    z->t+=12; /* jr $0124 */
    goto L_0124;
L_011C:
    CHK(0x011Cu);
    z->t+=19; /* add a,(iy+12) */
    zt_z80_alu(z,0,zt_z80_rd(z,(uint16_t)(z->iy+(12))));
    goto L_011F;
L_011F:
    CHK(0x011Fu);
    z->t+=12; /* jr c,$0129 */
    if((z->f&ZF_C)) goto L_0129;
    z->t-=5;
    goto L_0121;
L_0121:
    CHK(0x0121u);
    z->t+=4; /* cp b */
    zt_z80_alu(z,7,z->b);
    goto L_0122;
L_0122:
    CHK(0x0122u);
    z->t+=12; /* jr nc,$0129 */
    if(!(z->f&ZF_C)) goto L_0129;
    z->t-=5;
    goto L_0124;
L_0124:
    CHK(0x0124u);
    z->t+=19; /* ld (iy+4),a */
    zt_z80_wr(z,(uint16_t)(z->iy+(4)),z->a);
    goto L_0127;
L_0127:
    CHK(0x0127u);
    z->t+=12; /* jr $015C */
    goto L_015C;
L_0129:
    CHK(0x0129u);
    z->t+=19; /* ld (iy+4),b */
    zt_z80_wr(z,(uint16_t)(z->iy+(4)),z->b);
    goto L_012C;
L_012C:
    CHK(0x012Cu);
    z->t+=19; /* ld (iy+24),$03 */
    zt_z80_wr(z,(uint16_t)(z->iy+(24)),0x03u);
    goto L_0130;
L_0130:
    CHK(0x0130u);
    z->t+=12; /* jr $015C */
    goto L_015C;
L_0132:
    CHK(0x0132u);
    z->t+=7; /* cp $04 */
    zt_z80_alu(z,7,0x04u);
    goto L_0134;
L_0134:
    CHK(0x0134u);
    z->t+=12; /* jr nz,$015C */
    if(!(z->f&ZF_Z)) goto L_015C;
    z->t-=5;
    goto L_0136;
L_0136:
    CHK(0x0136u);
    z->t+=19; /* ld (iy+40),$01 */
    zt_z80_wr(z,(uint16_t)(z->iy+(40)),0x01u);
    goto L_013A;
L_013A:
    CHK(0x013Au);
    z->t+=19; /* ld a,(iy+4) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->iy+(4))));
    goto L_013D;
L_013D:
    CHK(0x013Du);
    z->t+=19; /* add a,(iy+20) */
    zt_z80_alu(z,0,zt_z80_rd(z,(uint16_t)(z->iy+(20))));
    goto L_0140;
L_0140:
    CHK(0x0140u);
    z->t+=12; /* jr c,$0147 */
    if((z->f&ZF_C)) goto L_0147;
    z->t-=5;
    goto L_0142;
L_0142:
    CHK(0x0142u);
    z->t+=19; /* ld (iy+4),a */
    zt_z80_wr(z,(uint16_t)(z->iy+(4)),z->a);
    goto L_0145;
L_0145:
    CHK(0x0145u);
    z->t+=12; /* jr $015C */
    goto L_015C;
L_0147:
    CHK(0x0147u);
    z->t+=19; /* ld (iy+4),$FF */
    zt_z80_wr(z,(uint16_t)(z->iy+(4)),0xFFu);
    goto L_014B;
L_014B:
    CHK(0x014Bu);
    z->t+=19; /* ld (iy+24),$00 */
    zt_z80_wr(z,(uint16_t)(z->iy+(24)),0x00u);
    goto L_014F;
L_014F:
    CHK(0x014Fu);
    z->t+=7; /* ld a,$01 */
    z->a=(uint8_t)(0x01u);
    goto L_0151;
L_0151:
    CHK(0x0151u);
    z->t+=4; /* cp e */
    zt_z80_alu(z,7,z->e);
    goto L_0152;
L_0152:
    CHK(0x0152u);
    z->t+=12; /* jr nz,$015C */
    if(!(z->f&ZF_Z)) goto L_015C;
    z->t-=5;
    goto L_0154;
L_0154:
    CHK(0x0154u);
    z->t+=14; /* ld ix,$17CE */
    z->ix=(uint16_t)(0x17CEu);
    goto L_0158;
L_0158:
    CHK(0x0158u);
    z->t+=23; /* res 5,(ix+0) */
    {uint16_t a_=(uint16_t)(z->ix+(0)); uint8_t r_=(uint8_t)(zt_z80_rd(z,a_)&(uint8_t)~(1u<<5)); zt_z80_wr(z,a_,r_); }
    goto L_015C;
L_015C:
    CHK(0x015Cu);
    z->t+=10; /* inc iy */
    z->iy=(uint16_t)(z->iy+1u);
    goto L_015E;
L_015E:
    CHK(0x015Eu);
    z->t+=7; /* ld a,$20 */
    z->a=(uint8_t)(0x20u);
    goto L_0160;
L_0160:
    CHK(0x0160u);
    z->t+=4; /* add a,d */
    zt_z80_alu(z,0,z->d);
    goto L_0161;
L_0161:
    CHK(0x0161u);
    z->t+=4; /* ld d,a */
    z->d=(uint8_t)(z->a);
    goto L_0162;
L_0162:
    CHK(0x0162u);
    z->t+=4; /* dec e */
    z->e=(uint8_t)(zt_z80_dec8(z,z->e));
    goto L_0163;
L_0163:
    CHK(0x0163u);
    z->t+=10; /* jp nz,$0071 */
    if(!(z->f&ZF_Z)) goto L_0071;
    goto L_0166;
L_0166:
    CHK(0x0166u);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x0169u); goto L_02B7;
L_0169:
    CHK(0x0169u);
    z->t+=14; /* ld iy,$0009 */
    z->iy=(uint16_t)(0x0009u);
    goto L_016D;
L_016D:
    CHK(0x016Du);
    z->t+=20; /* bit 0,(iy+40) */
    zt_z80_bit(z,0,zt_z80_rd(z,(uint16_t)(z->iy+(40))));
    goto L_0171;
L_0171:
    CHK(0x0171u);
    z->t+=12; /* jr z,$0185 */
    if((z->f&ZF_Z)) goto L_0185;
    z->t-=5;
    goto L_0173;
L_0173:
    CHK(0x0173u);
    z->t+=19; /* ld (iy+40),$00 */
    zt_z80_wr(z,(uint16_t)(z->iy+(40)),0x00u);
    goto L_0177;
L_0177:
    CHK(0x0177u);
    z->t+=19; /* ld a,(iy+4) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->iy+(4))));
    goto L_017A;
L_017A:
    CHK(0x017Au);
    z->t+=8; /* srl a */
    z->a=(uint8_t)(zt_z80_rot(z,7,z->a));
    goto L_017C;
L_017C:
    CHK(0x017Cu);
    z->t+=8; /* srl a */
    z->a=(uint8_t)(zt_z80_rot(z,7,z->a));
    goto L_017E;
L_017E:
    CHK(0x017Eu);
    z->t+=8; /* srl a */
    z->a=(uint8_t)(zt_z80_rot(z,7,z->a));
    goto L_0180;
L_0180:
    CHK(0x0180u);
    z->t+=8; /* srl a */
    z->a=(uint8_t)(zt_z80_rot(z,7,z->a));
    goto L_0182;
L_0182:
    CHK(0x0182u);
    z->t+=7; /* or $90 */
    zt_z80_alu(z,6,0x90u);
    goto L_0184;
L_0184:
    CHK(0x0184u);
    z->t+=7; /* ld (hl),a */
    zt_z80_wr(z,HL,(uint8_t)(z->a));
    goto L_0185;
L_0185:
    CHK(0x0185u);
    z->t+=20; /* bit 0,(iy+41) */
    zt_z80_bit(z,0,zt_z80_rd(z,(uint16_t)(z->iy+(41))));
    goto L_0189;
L_0189:
    CHK(0x0189u);
    z->t+=12; /* jr z,$019D */
    if((z->f&ZF_Z)) goto L_019D;
    z->t-=5;
    goto L_018B;
L_018B:
    CHK(0x018Bu);
    z->t+=19; /* ld (iy+41),$00 */
    zt_z80_wr(z,(uint16_t)(z->iy+(41)),0x00u);
    goto L_018F;
L_018F:
    CHK(0x018Fu);
    z->t+=19; /* ld a,(iy+5) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->iy+(5))));
    goto L_0192;
L_0192:
    CHK(0x0192u);
    z->t+=8; /* srl a */
    z->a=(uint8_t)(zt_z80_rot(z,7,z->a));
    goto L_0194;
L_0194:
    CHK(0x0194u);
    z->t+=8; /* srl a */
    z->a=(uint8_t)(zt_z80_rot(z,7,z->a));
    goto L_0196;
L_0196:
    CHK(0x0196u);
    z->t+=8; /* srl a */
    z->a=(uint8_t)(zt_z80_rot(z,7,z->a));
    goto L_0198;
L_0198:
    CHK(0x0198u);
    z->t+=8; /* srl a */
    z->a=(uint8_t)(zt_z80_rot(z,7,z->a));
    goto L_019A;
L_019A:
    CHK(0x019Au);
    z->t+=7; /* or $B0 */
    zt_z80_alu(z,6,0xB0u);
    goto L_019C;
L_019C:
    CHK(0x019Cu);
    z->t+=7; /* ld (hl),a */
    zt_z80_wr(z,HL,(uint8_t)(z->a));
    goto L_019D;
L_019D:
    CHK(0x019Du);
    z->t+=20; /* bit 0,(iy+42) */
    zt_z80_bit(z,0,zt_z80_rd(z,(uint16_t)(z->iy+(42))));
    goto L_01A1;
L_01A1:
    CHK(0x01A1u);
    z->t+=12; /* jr z,$01B5 */
    if((z->f&ZF_Z)) goto L_01B5;
    z->t-=5;
    goto L_01A3;
L_01A3:
    CHK(0x01A3u);
    z->t+=19; /* ld (iy+42),$00 */
    zt_z80_wr(z,(uint16_t)(z->iy+(42)),0x00u);
    goto L_01A7;
L_01A7:
    CHK(0x01A7u);
    z->t+=19; /* ld a,(iy+6) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->iy+(6))));
    goto L_01AA;
L_01AA:
    CHK(0x01AAu);
    z->t+=8; /* srl a */
    z->a=(uint8_t)(zt_z80_rot(z,7,z->a));
    goto L_01AC;
L_01AC:
    CHK(0x01ACu);
    z->t+=8; /* srl a */
    z->a=(uint8_t)(zt_z80_rot(z,7,z->a));
    goto L_01AE;
L_01AE:
    CHK(0x01AEu);
    z->t+=8; /* srl a */
    z->a=(uint8_t)(zt_z80_rot(z,7,z->a));
    goto L_01B0;
L_01B0:
    CHK(0x01B0u);
    z->t+=8; /* srl a */
    z->a=(uint8_t)(zt_z80_rot(z,7,z->a));
    goto L_01B2;
L_01B2:
    CHK(0x01B2u);
    z->t+=7; /* or $D0 */
    zt_z80_alu(z,6,0xD0u);
    goto L_01B4;
L_01B4:
    CHK(0x01B4u);
    z->t+=7; /* ld (hl),a */
    zt_z80_wr(z,HL,(uint8_t)(z->a));
    goto L_01B5;
L_01B5:
    CHK(0x01B5u);
    z->t+=20; /* bit 0,(iy+43) */
    zt_z80_bit(z,0,zt_z80_rd(z,(uint16_t)(z->iy+(43))));
    goto L_01B9;
L_01B9:
    CHK(0x01B9u);
    z->t+=12; /* jr z,$01CD */
    if((z->f&ZF_Z)) goto L_01CD;
    z->t-=5;
    goto L_01BB;
L_01BB:
    CHK(0x01BBu);
    z->t+=19; /* ld (iy+43),$00 */
    zt_z80_wr(z,(uint16_t)(z->iy+(43)),0x00u);
    goto L_01BF;
L_01BF:
    CHK(0x01BFu);
    z->t+=19; /* ld a,(iy+7) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->iy+(7))));
    goto L_01C2;
L_01C2:
    CHK(0x01C2u);
    z->t+=8; /* srl a */
    z->a=(uint8_t)(zt_z80_rot(z,7,z->a));
    goto L_01C4;
L_01C4:
    CHK(0x01C4u);
    z->t+=8; /* srl a */
    z->a=(uint8_t)(zt_z80_rot(z,7,z->a));
    goto L_01C6;
L_01C6:
    CHK(0x01C6u);
    z->t+=8; /* srl a */
    z->a=(uint8_t)(zt_z80_rot(z,7,z->a));
    goto L_01C8;
L_01C8:
    CHK(0x01C8u);
    z->t+=8; /* srl a */
    z->a=(uint8_t)(zt_z80_rot(z,7,z->a));
    goto L_01CA;
L_01CA:
    CHK(0x01CAu);
    z->t+=7; /* or $F0 */
    zt_z80_alu(z,6,0xF0u);
    goto L_01CC;
L_01CC:
    CHK(0x01CCu);
    z->t+=7; /* ld (hl),a */
    zt_z80_wr(z,HL,(uint8_t)(z->a));
    goto L_01CD;
L_01CD:
    CHK(0x01CDu);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x01D0u); goto L_02B7;
L_01D0:
    CHK(0x01D0u);
    z->t+=10; /* ret */
    z->pc=zt_z80_pop(z); goto dispatch;
L_01D1:
    CHK(0x01D1u);
    z->t+=11; /* push bc */
    zt_z80_push(z,BC);
    goto L_01D2;
L_01D2:
    CHK(0x01D2u);
    z->t+=11; /* push hl */
    zt_z80_push(z,HL);
    goto L_01D3;
L_01D3:
    CHK(0x01D3u);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x01D6u); goto L_02B7;
L_01D6:
    CHK(0x01D6u);
    z->t+=17; /* call $0302 */
    zt_z80_push(z,0x01D9u); goto L_0302;
L_01D9:
    CHK(0x01D9u);
    z->t+=13; /* ld a,($0036) */
    z->a=zt_z80_rd(z,0x0036u);
    goto L_01DC;
L_01DC:
    CHK(0x01DCu);
    z->t+=4; /* ld b,a */
    z->b=(uint8_t)(z->a);
    goto L_01DD;
L_01DD:
    CHK(0x01DDu);
    z->t+=13; /* ld a,($0037) */
    z->a=zt_z80_rd(z,0x0037u);
    goto L_01E0;
L_01E0:
    CHK(0x01E0u);
    z->t+=4; /* cp b */
    zt_z80_alu(z,7,z->b);
    goto L_01E1;
L_01E1:
    CHK(0x01E1u);
    z->t+=12; /* jr z,$01D3 */
    if((z->f&ZF_Z)) goto L_01D3;
    z->t-=5;
    goto L_01E3;
L_01E3:
    CHK(0x01E3u);
    z->t+=7; /* ld b,$00 */
    z->b=(uint8_t)(0x00u);
    goto L_01E5;
L_01E5:
    CHK(0x01E5u);
    z->t+=4; /* ld c,a */
    z->c=(uint8_t)(z->a);
    goto L_01E6;
L_01E6:
    CHK(0x01E6u);
    z->t+=10; /* ld hl,$1B40 */
    {uint16_t v_=(uint16_t)(0x1B40u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_01E9;
L_01E9:
    CHK(0x01E9u);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x01ECu); goto L_02B7;
L_01EC:
    CHK(0x01ECu);
    z->t+=11; /* add hl,bc */
    {uint16_t v_=(uint16_t)(zt_z80_add16(z,HL,BC)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_01ED;
L_01ED:
    CHK(0x01EDu);
    z->t+=4; /* inc a */
    z->a=(uint8_t)(zt_z80_inc8(z,z->a));
    goto L_01EE;
L_01EE:
    CHK(0x01EEu);
    z->t+=7; /* and $3F */
    zt_z80_alu(z,4,0x3Fu);
    goto L_01F0;
L_01F0:
    CHK(0x01F0u);
    z->t+=13; /* ld ($0037),a */
    zt_z80_wr(z,0x0037u,z->a);
    goto L_01F3;
L_01F3:
    CHK(0x01F3u);
    z->t+=7; /* ld a,(hl) */
    z->a=(uint8_t)(zt_z80_rd(z,HL));
    goto L_01F4;
L_01F4:
    CHK(0x01F4u);
    z->t+=10; /* pop hl */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_01F5;
L_01F5:
    CHK(0x01F5u);
    z->t+=10; /* pop bc */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->b=(uint8_t)(v_>>8); z->c=(uint8_t)v_;}
    goto L_01F6;
L_01F6:
    CHK(0x01F6u);
    z->t+=10; /* ret */
    z->pc=zt_z80_pop(z); goto dispatch;
L_01F9:
    CHK(0x01F9u);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x01FCu); goto L_02B7;
L_01FC:
    CHK(0x01FCu);
    z->t+=15; /* push ix */
    zt_z80_push(z,z->ix);
    goto L_01FE;
L_01FE:
    CHK(0x01FEu);
    z->t+=14; /* ld ix,$1B20 */
    z->ix=(uint16_t)(0x1B20u);
    goto L_0202;
L_0202:
    CHK(0x0202u);
    z->t+=16; /* ld ($01F7),hl */
    zt_z80_wr16(z,0x01F7u,HL);
    goto L_0205;
L_0205:
    CHK(0x0205u);
    z->t+=8; /* res 7,h */
    z->h=(uint8_t)(z->h&(uint8_t)~(1u<<7));
    goto L_0207;
L_0207:
    CHK(0x0207u);
    z->t+=7; /* ld b,$00 */
    z->b=(uint8_t)(0x00u);
    goto L_0209;
L_0209:
    CHK(0x0209u);
    z->t+=4; /* dec c */
    z->c=(uint8_t)(zt_z80_dec8(z,z->c));
    goto L_020A;
L_020A:
    CHK(0x020Au);
    z->t+=11; /* add hl,bc */
    {uint16_t v_=(uint16_t)(zt_z80_add16(z,HL,BC)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_020B;
L_020B:
    CHK(0x020Bu);
    z->t+=8; /* bit 7,h */
    zt_z80_bit(z,7,z->h);
    goto L_020D;
L_020D:
    CHK(0x020Du);
    z->t+=12; /* jr nz,$021A */
    if(!(z->f&ZF_Z)) goto L_021A;
    z->t-=5;
    goto L_020F;
L_020F:
    CHK(0x020Fu);
    z->t+=16; /* ld hl,($01F7) */
    {uint16_t v_=(uint16_t)(zt_z80_rd16(z,0x01F7u)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0212;
L_0212:
    CHK(0x0212u);
    z->t+=4; /* inc c */
    z->c=(uint8_t)(zt_z80_inc8(z,z->c));
    goto L_0213;
L_0213:
    CHK(0x0213u);
    z->t+=4; /* ld b,a */
    z->b=(uint8_t)(z->a);
    goto L_0214;
L_0214:
    CHK(0x0214u);
    z->t+=17; /* call $023D */
    zt_z80_push(z,0x0217u); goto L_023D;
L_0217:
    CHK(0x0217u);
    z->t+=14; /* pop ix */
    z->ix=(uint16_t)(zt_z80_pop(z));
    goto L_0219;
L_0219:
    CHK(0x0219u);
    z->t+=10; /* ret */
    z->pc=zt_z80_pop(z); goto dispatch;
L_021A:
    CHK(0x021Au);
    z->t+=4; /* ld b,a */
    z->b=(uint8_t)(z->a);
    goto L_021B;
L_021B:
    CHK(0x021Bu);
    z->t+=11; /* push bc */
    zt_z80_push(z,BC);
    goto L_021C;
L_021C:
    CHK(0x021Cu);
    z->t+=11; /* push hl */
    zt_z80_push(z,HL);
    goto L_021D;
L_021D:
    CHK(0x021Du);
    z->t+=4; /* ld a,c */
    z->a=(uint8_t)(z->c);
    goto L_021E;
L_021E:
    CHK(0x021Eu);
    z->t+=4; /* sub l */
    zt_z80_alu(z,2,z->l);
    goto L_021F;
L_021F:
    CHK(0x021Fu);
    z->t+=4; /* ld c,a */
    z->c=(uint8_t)(z->a);
    goto L_0220;
L_0220:
    CHK(0x0220u);
    z->t+=16; /* ld hl,($01F7) */
    {uint16_t v_=(uint16_t)(zt_z80_rd16(z,0x01F7u)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0223;
L_0223:
    CHK(0x0223u);
    z->t+=17; /* call $023D */
    zt_z80_push(z,0x0226u); goto L_023D;
L_0226:
    CHK(0x0226u);
    z->t+=10; /* pop hl */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0227;
L_0227:
    CHK(0x0227u);
    z->t+=10; /* pop bc */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->b=(uint8_t)(v_>>8); z->c=(uint8_t)v_;}
    goto L_0228;
L_0228:
    CHK(0x0228u);
    z->t+=4; /* ld c,l */
    z->c=(uint8_t)(z->l);
    goto L_0229;
L_0229:
    CHK(0x0229u);
    z->t+=4; /* inc c */
    z->c=(uint8_t)(zt_z80_inc8(z,z->c));
    goto L_022A;
L_022A:
    CHK(0x022Au);
    z->t+=13; /* ld a,($01F8) */
    z->a=zt_z80_rd(z,0x01F8u);
    goto L_022D;
L_022D:
    CHK(0x022Du);
    z->t+=7; /* and $80 */
    zt_z80_alu(z,4,0x80u);
    goto L_022F;
L_022F:
    CHK(0x022Fu);
    z->t+=7; /* add a,$80 */
    zt_z80_alu(z,0,0x80u);
    goto L_0231;
L_0231:
    CHK(0x0231u);
    z->t+=4; /* ld h,a */
    z->h=(uint8_t)(z->a);
    goto L_0232;
L_0232:
    CHK(0x0232u);
    z->t+=7; /* ld l,$00 */
    z->l=(uint8_t)(0x00u);
    goto L_0234;
L_0234:
    CHK(0x0234u);
    z->t+=12; /* jr nc,$0237 */
    if(!(z->f&ZF_C)) goto L_0237;
    z->t-=5;
    goto L_0236;
L_0236:
    CHK(0x0236u);
    z->t+=4; /* inc b */
    z->b=(uint8_t)(zt_z80_inc8(z,z->b));
    goto L_0237;
L_0237:
    CHK(0x0237u);
    z->t+=17; /* call $023D */
    zt_z80_push(z,0x023Au); goto L_023D;
L_023A:
    CHK(0x023Au);
    z->t+=14; /* pop ix */
    z->ix=(uint16_t)(zt_z80_pop(z));
    goto L_023C;
L_023C:
    CHK(0x023Cu);
    z->t+=10; /* ret */
    z->pc=zt_z80_pop(z); goto dispatch;
L_023D:
    CHK(0x023Du);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x0240u); goto L_02B7;
L_0240:
    CHK(0x0240u);
    z->t+=11; /* push de */
    zt_z80_push(z,DE);
    goto L_0241;
L_0241:
    CHK(0x0241u);
    z->t+=10; /* ld de,$6000 */
    {uint16_t v_=(uint16_t)(0x6000u); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_0244;
L_0244:
    CHK(0x0244u);
    z->t+=4; /* ld a,h */
    z->a=(uint8_t)(z->h);
    goto L_0245;
L_0245:
    CHK(0x0245u);
    z->t+=8; /* rlc a */
    z->a=(uint8_t)(zt_z80_rot(z,0,z->a));
    goto L_0247;
L_0247:
    CHK(0x0247u);
    z->t+=7; /* ld (de),a */
    zt_z80_wr(z,DE,z->a);
    goto L_0248;
L_0248:
    CHK(0x0248u);
    z->t+=4; /* ld a,b */
    z->a=(uint8_t)(z->b);
    goto L_0249;
L_0249:
    CHK(0x0249u);
    z->t+=7; /* ld (de),a */
    zt_z80_wr(z,DE,z->a);
    goto L_024A;
L_024A:
    CHK(0x024Au);
    z->t+=4; /* rra */
    {unsigned c_=z->a&1u; z->a=(uint8_t)((z->a>>1)|((z->f&ZF_C)<<7)); z->f=(uint8_t)((z->f&(ZF_S|ZF_Z|ZF_P))|(z->a&(ZF_X|ZF_Y))|c_);}
    goto L_024B;
L_024B:
    CHK(0x024Bu);
    z->t+=7; /* ld (de),a */
    zt_z80_wr(z,DE,z->a);
    goto L_024C;
L_024C:
    CHK(0x024Cu);
    z->t+=4; /* rra */
    {unsigned c_=z->a&1u; z->a=(uint8_t)((z->a>>1)|((z->f&ZF_C)<<7)); z->f=(uint8_t)((z->f&(ZF_S|ZF_Z|ZF_P))|(z->a&(ZF_X|ZF_Y))|c_);}
    goto L_024D;
L_024D:
    CHK(0x024Du);
    z->t+=7; /* ld (de),a */
    zt_z80_wr(z,DE,z->a);
    goto L_024E;
L_024E:
    CHK(0x024Eu);
    z->t+=4; /* rra */
    {unsigned c_=z->a&1u; z->a=(uint8_t)((z->a>>1)|((z->f&ZF_C)<<7)); z->f=(uint8_t)((z->f&(ZF_S|ZF_Z|ZF_P))|(z->a&(ZF_X|ZF_Y))|c_);}
    goto L_024F;
L_024F:
    CHK(0x024Fu);
    z->t+=7; /* ld (de),a */
    zt_z80_wr(z,DE,z->a);
    goto L_0250;
L_0250:
    CHK(0x0250u);
    z->t+=4; /* rra */
    {unsigned c_=z->a&1u; z->a=(uint8_t)((z->a>>1)|((z->f&ZF_C)<<7)); z->f=(uint8_t)((z->f&(ZF_S|ZF_Z|ZF_P))|(z->a&(ZF_X|ZF_Y))|c_);}
    goto L_0251;
L_0251:
    CHK(0x0251u);
    z->t+=7; /* ld (de),a */
    zt_z80_wr(z,DE,z->a);
    goto L_0252;
L_0252:
    CHK(0x0252u);
    z->t+=4; /* rra */
    {unsigned c_=z->a&1u; z->a=(uint8_t)((z->a>>1)|((z->f&ZF_C)<<7)); z->f=(uint8_t)((z->f&(ZF_S|ZF_Z|ZF_P))|(z->a&(ZF_X|ZF_Y))|c_);}
    goto L_0253;
L_0253:
    CHK(0x0253u);
    z->t+=7; /* ld (de),a */
    zt_z80_wr(z,DE,z->a);
    goto L_0254;
L_0254:
    CHK(0x0254u);
    z->t+=4; /* rra */
    {unsigned c_=z->a&1u; z->a=(uint8_t)((z->a>>1)|((z->f&ZF_C)<<7)); z->f=(uint8_t)((z->f&(ZF_S|ZF_Z|ZF_P))|(z->a&(ZF_X|ZF_Y))|c_);}
    goto L_0255;
L_0255:
    CHK(0x0255u);
    z->t+=7; /* ld (de),a */
    zt_z80_wr(z,DE,z->a);
    goto L_0256;
L_0256:
    CHK(0x0256u);
    z->t+=4; /* rra */
    {unsigned c_=z->a&1u; z->a=(uint8_t)((z->a>>1)|((z->f&ZF_C)<<7)); z->f=(uint8_t)((z->f&(ZF_S|ZF_Z|ZF_P))|(z->a&(ZF_X|ZF_Y))|c_);}
    goto L_0257;
L_0257:
    CHK(0x0257u);
    z->t+=7; /* ld (de),a */
    zt_z80_wr(z,DE,z->a);
    goto L_0258;
L_0258:
    CHK(0x0258u);
    z->t+=10; /* pop de */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_0259;
L_0259:
    CHK(0x0259u);
    z->t+=8; /* set 7,h */
    z->h=(uint8_t)(z->h|(1u<<7));
    goto L_025B;
L_025B:
    CHK(0x025Bu);
    z->t+=4; /* ld a,c */
    z->a=(uint8_t)(z->c);
    goto L_025C;
L_025C:
    CHK(0x025Cu);
    z->t+=7; /* ld b,$00 */
    z->b=(uint8_t)(0x00u);
    goto L_025E;
L_025E:
    CHK(0x025Eu);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x0261u); goto L_02B7;
L_0261:
    CHK(0x0261u);
    z->t+=23; /* set 0,(ix+1) */
    {uint16_t a_=(uint16_t)(z->ix+(1)); uint8_t r_=(uint8_t)(zt_z80_rd(z,a_)|(1u<<0)); zt_z80_wr(z,a_,r_); }
    goto L_0265;
L_0265:
    CHK(0x0265u);
    z->t+=7; /* sub $07 */
    zt_z80_alu(z,2,0x07u);
    goto L_0267;
L_0267:
    CHK(0x0267u);
    z->t+=12; /* jr c,$027A */
    if((z->f&ZF_C)) goto L_027A;
    z->t-=5;
    goto L_0269;
L_0269:
    CHK(0x0269u);
    z->t+=7; /* ld c,$06 */
    z->c=(uint8_t)(0x06u);
    goto L_026B;
L_026B:
    CHK(0x026Bu);
    z->t+=20; /* bit 0,(ix+0) */
    zt_z80_bit(z,0,zt_z80_rd(z,(uint16_t)(z->ix+(0))));
    goto L_026F;
L_026F:
    CHK(0x026Fu);
    z->t+=12; /* jr nz,$028D */
    if(!(z->f&ZF_Z)) goto L_028D;
    z->t-=5;
    goto L_0271;
L_0271:
    CHK(0x0271u);
    z->t+=21; /* ldir */
    { uint8_t v_=zt_z80_rd(z,HL); zt_z80_wr(z,DE,v_); {uint16_t v_=(uint16_t)(HL+1u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;} {uint16_t v_=(uint16_t)(DE+1u); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;} {uint16_t v_=(uint16_t)(BC-1u); z->b=(uint8_t)(v_>>8); z->c=(uint8_t)v_;}
      {unsigned n_=(unsigned)v_+z->a; z->f=(uint8_t)((z->f&(ZF_S|ZF_Z|ZF_C))|(BC?ZF_P:0u)|(n_&ZF_X)|((n_<<4)&ZF_Y));} }
    if(BC){ goto L_0271; } z->t-=5;
    goto L_0273;
L_0273:
    CHK(0x0273u);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x0276u); goto L_02B7;
L_0276:
    CHK(0x0276u);
    z->t+=7; /* sub $06 */
    zt_z80_alu(z,2,0x06u);
    goto L_0278;
L_0278:
    CHK(0x0278u);
    z->t+=12; /* jr nc,$0269 */
    if(!(z->f&ZF_C)) goto L_0269;
    z->t-=5;
    goto L_027A;
L_027A:
    CHK(0x027Au);
    z->t+=7; /* add a,$07 */
    zt_z80_alu(z,0,0x07u);
    goto L_027C;
L_027C:
    CHK(0x027Cu);
    z->t+=4; /* ld c,a */
    z->c=(uint8_t)(z->a);
    goto L_027D;
L_027D:
    CHK(0x027Du);
    z->t+=20; /* bit 0,(ix+0) */
    zt_z80_bit(z,0,zt_z80_rd(z,(uint16_t)(z->ix+(0))));
    goto L_0281;
L_0281:
    CHK(0x0281u);
    z->t+=12; /* jr nz,$02A0 */
    if(!(z->f&ZF_Z)) goto L_02A0;
    z->t-=5;
    goto L_0283;
L_0283:
    CHK(0x0283u);
    z->t+=21; /* ldir */
    { uint8_t v_=zt_z80_rd(z,HL); zt_z80_wr(z,DE,v_); {uint16_t v_=(uint16_t)(HL+1u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;} {uint16_t v_=(uint16_t)(DE+1u); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;} {uint16_t v_=(uint16_t)(BC-1u); z->b=(uint8_t)(v_>>8); z->c=(uint8_t)v_;}
      {unsigned n_=(unsigned)v_+z->a; z->f=(uint8_t)((z->f&(ZF_S|ZF_Z|ZF_C))|(BC?ZF_P:0u)|(n_&ZF_X)|((n_<<4)&ZF_Y));} }
    if(BC){ goto L_0283; } z->t-=5;
    goto L_0285;
L_0285:
    CHK(0x0285u);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x0288u); goto L_02B7;
L_0288:
    CHK(0x0288u);
    z->t+=23; /* res 0,(ix+1) */
    {uint16_t a_=(uint16_t)(z->ix+(1)); uint8_t r_=(uint8_t)(zt_z80_rd(z,a_)&(uint8_t)~(1u<<0)); zt_z80_wr(z,a_,r_); }
    goto L_028C;
L_028C:
    CHK(0x028Cu);
    z->t+=10; /* ret */
    z->pc=zt_z80_pop(z); goto dispatch;
L_028D:
    CHK(0x028Du);
    z->t+=23; /* res 0,(ix+1) */
    {uint16_t a_=(uint16_t)(z->ix+(1)); uint8_t r_=(uint8_t)(zt_z80_rd(z,a_)&(uint8_t)~(1u<<0)); zt_z80_wr(z,a_,r_); }
    goto L_0291;
L_0291:
    CHK(0x0291u);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x0294u); goto L_02B7;
L_0294:
    CHK(0x0294u);
    z->t+=20; /* bit 0,(ix+0) */
    zt_z80_bit(z,0,zt_z80_rd(z,(uint16_t)(z->ix+(0))));
    goto L_0298;
L_0298:
    CHK(0x0298u);
    z->t+=12; /* jr nz,$0291 */
    if(!(z->f&ZF_Z)) goto L_0291;
    z->t-=5;
    goto L_029A;
L_029A:
    CHK(0x029Au);
    z->t+=23; /* set 0,(ix+1) */
    {uint16_t a_=(uint16_t)(z->ix+(1)); uint8_t r_=(uint8_t)(zt_z80_rd(z,a_)|(1u<<0)); zt_z80_wr(z,a_,r_); }
    goto L_029E;
L_029E:
    CHK(0x029Eu);
    z->t+=12; /* jr $0271 */
    goto L_0271;
L_02A0:
    CHK(0x02A0u);
    z->t+=23; /* res 0,(ix+1) */
    {uint16_t a_=(uint16_t)(z->ix+(1)); uint8_t r_=(uint8_t)(zt_z80_rd(z,a_)&(uint8_t)~(1u<<0)); zt_z80_wr(z,a_,r_); }
    goto L_02A4;
L_02A4:
    CHK(0x02A4u);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x02A7u); goto L_02B7;
L_02A7:
    CHK(0x02A7u);
    z->t+=20; /* bit 0,(ix+0) */
    zt_z80_bit(z,0,zt_z80_rd(z,(uint16_t)(z->ix+(0))));
    goto L_02AB;
L_02AB:
    CHK(0x02ABu);
    z->t+=12; /* jr nz,$02A4 */
    if(!(z->f&ZF_Z)) goto L_02A4;
    z->t-=5;
    goto L_02AD;
L_02AD:
    CHK(0x02ADu);
    z->t+=23; /* set 0,(ix+1) */
    {uint16_t a_=(uint16_t)(z->ix+(1)); uint8_t r_=(uint8_t)(zt_z80_rd(z,a_)|(1u<<0)); zt_z80_wr(z,a_,r_); }
    goto L_02B1;
L_02B1:
    CHK(0x02B1u);
    z->t+=12; /* jr $0283 */
    goto L_0283;
L_02B7:
    CHK(0x02B7u);
    /* self-modified by the original driver: $02B7, $02B8 */
    {
    if(z->ram[0x02B7]==0x00) {
        z->t+=4; /* nop */
        goto L_02B8;
    }
    if(z->ram[0x02B7]==0x18 && z->ram[0x02B8]==0x00) {
        z->t+=12; /* jr $02B9 */
        goto L_02B9;
    }
    if(z->ram[0x02B7]==0x18 && z->ram[0x02B8]==0x08) {
        z->t+=12; /* jr $02C1 */
        goto L_02C1;
    }
    if(z->ram[0x02B7]==0x18 && z->ram[0x02B8]==0x26) {
        z->t+=12; /* jr $02DF */
        goto L_02DF;
    }
    if(z->ram[0x02B7]==0xC9) {
        z->t+=10; /* ret */
        z->pc=zt_z80_pop(z); goto dispatch;
    }
    if(z->ram[0x02B7]==0xD9) {
        z->t+=4; /* exx */
        {uint8_t t_=z->b;z->b=z->b_;z->b_=t_;}
        {uint8_t t_=z->c;z->c=z->c_;z->c_=t_;}
        {uint8_t t_=z->d;z->d=z->d_;z->d_=t_;}
        {uint8_t t_=z->e;z->e=z->e_;z->e_=t_;}
        {uint8_t t_=z->h;z->h=z->h_;z->h_=t_;}
        {uint8_t t_=z->l;z->l=z->l_;z->l_=t_;}
        goto L_02B8;
    }
    z->fault=1; z->fault_pc=0x02B7; z->fault_info=0x5EC; return; }
L_02B8:
    CHK(0x02B8u);
    /* self-modified by the original driver: $02B8 */
    {
    if(z->ram[0x02B8]==0x00) {
        z->t+=4; /* nop */
        goto L_02B9;
    }
    if(z->ram[0x02B8]==0x08) {
        z->t+=4; /* ex af,af' */
        {uint8_t t_=z->a;z->a=z->a_;z->a_=t_; t_=z->f;z->f=z->f_;z->f_=t_;}
        goto L_02B9;
    }
    if(z->ram[0x02B8]==0x26) {
        z->t+=7; /* ld h,$36 */
        z->h=(uint8_t)(0x36u);
        goto L_02BA;
    }
    z->fault=1; z->fault_pc=0x02B8; z->fault_info=0x5EC; return; }
L_02B9:
    CHK(0x02B9u);
    z->t+=10; /* ld (hl),$27 */
    zt_z80_wr(z,HL,(uint8_t)(0x27u));
    goto L_02BB;
L_02BA:
    CHK(0x02BAu);
    z->t+=4; /* daa */
    zt_z80_daa(z);
    goto L_02BB;
L_02BB:
    CHK(0x02BBu);
    z->t+=12; /* bit 0,(hl) */
    zt_z80_bit(z,0,zt_z80_rd(z,HL));
    goto L_02BD;
L_02BD:
    CHK(0x02BDu);
    z->t+=10; /* jp z,$02BB */
    if((z->f&ZF_Z)) goto L_02BB;
    goto L_02C0;
L_02C0:
    CHK(0x02C0u);
    z->t+=4; /* inc l */
    z->l=(uint8_t)(zt_z80_inc8(z,z->l));
    goto L_02C1;
L_02C1:
    CHK(0x02C1u);
    z->t+=7; /* ld (hl),b */
    zt_z80_wr(z,HL,(uint8_t)(z->b));
    goto L_02C2;
L_02C2:
    CHK(0x02C2u);
    z->t+=4; /* dec l */
    z->l=(uint8_t)(zt_z80_dec8(z,z->l));
    goto L_02C3;
L_02C3:
    CHK(0x02C3u);
    z->t+=7; /* ld a,(de) */
    z->a=zt_z80_rd(z,DE);
    goto L_02C4;
L_02C4:
    CHK(0x02C4u);
    /* self-modified by the original driver: $02C4, $02C5 */
    {
    if(z->ram[0x02C4]==0x00) {
        z->t+=4; /* nop */
        goto L_02C5;
    }
    if(z->ram[0x02C4]==0x18 && z->ram[0x02C5]==0x00) {
        z->t+=12; /* jr $02C6 */
        goto L_02C6;
    }
    if(z->ram[0x02C4]==0x18 && z->ram[0x02C5]==0x26) {
        z->t+=12; /* jr $02EC */
        goto L_02EC;
    }
    z->fault=1; z->fault_pc=0x02C4; z->fault_info=0x5EC; return; }
L_02C5:
    CHK(0x02C5u);
    /* self-modified by the original driver: $02C5 */
    {
    if(z->ram[0x02C5]==0x00) {
        z->t+=4; /* nop */
        goto L_02C6;
    }
    if(z->ram[0x02C5]==0x26) {
        z->t+=7; /* ld h,$00 */
        z->h=(uint8_t)(0x00u);
        goto L_02C7;
    }
    z->fault=1; z->fault_pc=0x02C5; z->fault_info=0x5EC; return; }
L_02C6:
    CHK(0x02C6u);
    z->t+=4; /* nop */
    goto L_02C7;
L_02C7:
    CHK(0x02C7u);
    z->t+=4; /* inc e */
    z->e=(uint8_t)(zt_z80_inc8(z,z->e));
    goto L_02C8;
L_02C8:
    CHK(0x02C8u);
    z->t+=10; /* ld (hl),$2A */
    zt_z80_wr(z,HL,(uint8_t)(0x2Au));
    goto L_02CA;
L_02CA:
    CHK(0x02CAu);
    z->t+=6; /* inc hl */
    {uint16_t v_=(uint16_t)(HL+1u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_02CB;
L_02CB:
    CHK(0x02CBu);
    z->t+=7; /* ld (hl),a */
    zt_z80_wr(z,HL,(uint8_t)(z->a));
    goto L_02CC;
L_02CC:
    CHK(0x02CCu);
    z->t+=4; /* dec l */
    z->l=(uint8_t)(zt_z80_dec8(z,z->l));
    goto L_02CD;
L_02CD:
    CHK(0x02CDu);
    z->t+=4; /* ex af,af' */
    {uint8_t t_=z->a;z->a=z->a_;z->a_=t_; t_=z->f;z->f=z->f_;z->f_=t_;}
    goto L_02CE;
L_02CE:
    CHK(0x02CEu);
    z->t+=4; /* exx */
    {uint8_t t_=z->b;z->b=z->b_;z->b_=t_;}
    {uint8_t t_=z->c;z->c=z->c_;z->c_=t_;}
    {uint8_t t_=z->d;z->d=z->d_;z->d_=t_;}
    {uint8_t t_=z->e;z->e=z->e_;z->e_=t_;}
    {uint8_t t_=z->h;z->h=z->h_;z->h_=t_;}
    {uint8_t t_=z->l;z->l=z->l_;z->l_=t_;}
    goto L_02CF;
L_02CF:
    CHK(0x02CFu);
    /* self-modified by the original driver: $02CF */
    {
    if(z->ram[0x02CF]==0x00) {
        z->t+=4; /* nop */
        goto L_02D0;
    }
    if(z->ram[0x02CF]==0xC9) {
        z->t+=10; /* ret */
        z->pc=zt_z80_pop(z); goto dispatch;
    }
    z->fault=1; z->fault_pc=0x02CF; z->fault_info=0x5EC; return; }
L_02D0:
    CHK(0x02D0u);
    z->t+=4; /* ex af,af' */
    {uint8_t t_=z->a;z->a=z->a_;z->a_=t_; t_=z->f;z->f=z->f_;z->f_=t_;}
    goto L_02D1;
L_02D1:
    CHK(0x02D1u);
    z->t+=13; /* ld a,($02B3) */
    z->a=zt_z80_rd(z,0x02B3u);
    goto L_02D4;
L_02D4:
    CHK(0x02D4u);
    z->t+=13; /* ld ($02B7),a */
    zt_z80_wr(z,0x02B7u,z->a);
    goto L_02D7;
L_02D7:
    CHK(0x02D7u);
    z->t+=13; /* ld a,($02B4) */
    z->a=zt_z80_rd(z,0x02B4u);
    goto L_02DA;
L_02DA:
    CHK(0x02DAu);
    z->t+=13; /* ld ($02B8),a */
    zt_z80_wr(z,0x02B8u,z->a);
    goto L_02DD;
L_02DD:
    CHK(0x02DDu);
    z->t+=4; /* ex af,af' */
    {uint8_t t_=z->a;z->a=z->a_;z->a_=t_; t_=z->f;z->f=z->f_;z->f_=t_;}
    goto L_02DE;
L_02DE:
    CHK(0x02DEu);
    z->t+=10; /* ret */
    z->pc=zt_z80_pop(z); goto dispatch;
L_02DF:
    CHK(0x02DFu);
    z->t+=4; /* ex af,af' */
    {uint8_t t_=z->a;z->a=z->a_;z->a_=t_; t_=z->f;z->f=z->f_;z->f_=t_;}
    goto L_02E0;
L_02E0:
    CHK(0x02E0u);
    z->t+=7; /* ld a,$D9 */
    z->a=(uint8_t)(0xD9u);
    goto L_02E2;
L_02E2:
    CHK(0x02E2u);
    z->t+=13; /* ld ($02B7),a */
    zt_z80_wr(z,0x02B7u,z->a);
    goto L_02E5;
L_02E5:
    CHK(0x02E5u);
    z->t+=7; /* ld a,$08 */
    z->a=(uint8_t)(0x08u);
    goto L_02E7;
L_02E7:
    CHK(0x02E7u);
    z->t+=13; /* ld ($02B8),a */
    zt_z80_wr(z,0x02B8u,z->a);
    goto L_02EA;
L_02EA:
    CHK(0x02EAu);
    z->t+=4; /* ex af,af' */
    {uint8_t t_=z->a;z->a=z->a_;z->a_=t_; t_=z->f;z->f=z->f_;z->f_=t_;}
    goto L_02EB;
L_02EB:
    CHK(0x02EBu);
    z->t+=10; /* ret */
    z->pc=zt_z80_pop(z); goto dispatch;
L_02EC:
    CHK(0x02ECu);
    z->t+=8; /* rrc c */
    z->c=(uint8_t)(zt_z80_rot(z,1,z->c));
    goto L_02EE;
L_02EE:
    CHK(0x02EEu);
    z->t+=12; /* jr c,$02F8 */
    if((z->f&ZF_C)) goto L_02F8;
    z->t-=5;
    goto L_02F0;
L_02F0:
    CHK(0x02F0u);
    z->t+=4; /* rla */
    {unsigned c_=z->a>>7; z->a=(uint8_t)((z->a<<1)|(z->f&ZF_C)); z->f=(uint8_t)((z->f&(ZF_S|ZF_Z|ZF_P))|(z->a&(ZF_X|ZF_Y))|c_);}
    goto L_02F1;
L_02F1:
    CHK(0x02F1u);
    z->t+=4; /* rla */
    {unsigned c_=z->a>>7; z->a=(uint8_t)((z->a<<1)|(z->f&ZF_C)); z->f=(uint8_t)((z->f&(ZF_S|ZF_Z|ZF_P))|(z->a&(ZF_X|ZF_Y))|c_);}
    goto L_02F2;
L_02F2:
    CHK(0x02F2u);
    z->t+=4; /* rla */
    {unsigned c_=z->a>>7; z->a=(uint8_t)((z->a<<1)|(z->f&ZF_C)); z->f=(uint8_t)((z->f&(ZF_S|ZF_Z|ZF_P))|(z->a&(ZF_X|ZF_Y))|c_);}
    goto L_02F3;
L_02F3:
    CHK(0x02F3u);
    z->t+=4; /* rla */
    {unsigned c_=z->a>>7; z->a=(uint8_t)((z->a<<1)|(z->f&ZF_C)); z->f=(uint8_t)((z->f&(ZF_S|ZF_Z|ZF_P))|(z->a&(ZF_X|ZF_Y))|c_);}
    goto L_02F4;
L_02F4:
    CHK(0x02F4u);
    z->t+=7; /* and $F0 */
    zt_z80_alu(z,4,0xF0u);
    goto L_02F6;
L_02F6:
    CHK(0x02F6u);
    z->t+=12; /* jr $02C8 */
    goto L_02C8;
L_02F8:
    CHK(0x02F8u);
    z->t+=4; /* inc e */
    z->e=(uint8_t)(zt_z80_inc8(z,z->e));
    goto L_02F9;
L_02F9:
    CHK(0x02F9u);
    z->t+=12; /* jr $02F4 */
    goto L_02F4;
L_0302:
    CHK(0x0302u);
    /* self-modified by the original driver: $0302 */
    {
    if(z->ram[0x0302]==0x00) {
        z->t+=4; /* nop */
        goto L_0303;
    }
    if(z->ram[0x0302]==0xC9) {
        z->t+=10; /* ret */
        z->pc=zt_z80_pop(z); goto dispatch;
    }
    z->fault=1; z->fault_pc=0x0302; z->fault_info=0x5EC; return; }
L_0303:
    CHK(0x0303u);
    z->t+=11; /* push af */
    zt_z80_push(z,AF);
    goto L_0304;
L_0304:
    CHK(0x0304u);
    z->t+=13; /* ld a,($02FB) */
    z->a=zt_z80_rd(z,0x02FBu);
    goto L_0307;
L_0307:
    CHK(0x0307u);
    z->t+=4; /* exx */
    {uint8_t t_=z->b;z->b=z->b_;z->b_=t_;}
    {uint8_t t_=z->c;z->c=z->c_;z->c_=t_;}
    {uint8_t t_=z->d;z->d=z->d_;z->d_=t_;}
    {uint8_t t_=z->e;z->e=z->e_;z->e_=t_;}
    {uint8_t t_=z->h;z->h=z->h_;z->h_=t_;}
    {uint8_t t_=z->l;z->l=z->l_;z->l_=t_;}
    goto L_0308;
L_0308:
    CHK(0x0308u);
    z->t+=4; /* xor e */
    zt_z80_alu(z,5,z->e);
    goto L_0309;
L_0309:
    CHK(0x0309u);
    z->t+=4; /* exx */
    {uint8_t t_=z->b;z->b=z->b_;z->b_=t_;}
    {uint8_t t_=z->c;z->c=z->c_;z->c_=t_;}
    {uint8_t t_=z->d;z->d=z->d_;z->d_=t_;}
    {uint8_t t_=z->e;z->e=z->e_;z->e_=t_;}
    {uint8_t t_=z->h;z->h=z->h_;z->h_=t_;}
    {uint8_t t_=z->l;z->l=z->l_;z->l_=t_;}
    goto L_030A;
L_030A:
    CHK(0x030Au);
    z->t+=7; /* and $80 */
    zt_z80_alu(z,4,0x80u);
    goto L_030C;
L_030C:
    CHK(0x030Cu);
    z->t+=12; /* jr nz,$0314 */
    if(!(z->f&ZF_Z)) goto L_0314;
    z->t-=5;
    goto L_030E;
L_030E:
    CHK(0x030Eu);
    z->t+=10; /* pop af */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->a=(uint8_t)(v_>>8); z->f=(uint8_t)v_;}
    goto L_030F;
L_030F:
    CHK(0x030Fu);
    z->t+=10; /* ret */
    z->pc=zt_z80_pop(z); goto dispatch;
L_0310:
    CHK(0x0310u);
    z->t+=17; /* call $0041 */
    zt_z80_push(z,0x0313u); goto L_0041;
L_0313:
    CHK(0x0313u);
    z->t+=11; /* push af */
    zt_z80_push(z,AF);
    goto L_0314;
L_0314:
    CHK(0x0314u);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x0317u); goto L_02B7;
L_0317:
    CHK(0x0317u);
    z->t+=11; /* push bc */
    zt_z80_push(z,BC);
    goto L_0318;
L_0318:
    CHK(0x0318u);
    z->t+=11; /* push de */
    zt_z80_push(z,DE);
    goto L_0319;
L_0319:
    CHK(0x0319u);
    z->t+=11; /* push hl */
    zt_z80_push(z,HL);
    goto L_031A;
L_031A:
    CHK(0x031Au);
    z->t+=13; /* ld a,($0301) */
    z->a=zt_z80_rd(z,0x0301u);
    goto L_031D;
L_031D:
    CHK(0x031Du);
    z->t+=7; /* cp $07 */
    zt_z80_alu(z,7,0x07u);
    goto L_031F;
L_031F:
    CHK(0x031Fu);
    z->t+=10; /* jp nc,$03CC */
    if(!(z->f&ZF_C)) goto L_03CC;
    goto L_0322;
L_0322:
    CHK(0x0322u);
    z->t+=16; /* ld hl,($02FF) */
    {uint16_t v_=(uint16_t)(zt_z80_rd16(z,0x02FFu)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0325;
L_0325:
    CHK(0x0325u);
    z->t+=10; /* ld bc,$0080 */
    {uint16_t v_=(uint16_t)(0x0080u); z->b=(uint8_t)(v_>>8); z->c=(uint8_t)v_;}
    goto L_0328;
L_0328:
    CHK(0x0328u);
    z->t+=4; /* scf */
    z->f=(uint8_t)((z->f&(ZF_S|ZF_Z|ZF_P))|ZF_C|(z->a&(ZF_X|ZF_Y)));
    goto L_0329;
L_0329:
    CHK(0x0329u);
    z->t+=4; /* ccf */
    z->f=(uint8_t)(((z->f&(ZF_S|ZF_Z|ZF_P|ZF_C))|((z->f&ZF_C)?ZF_H:0u)|(z->a&(ZF_X|ZF_Y)))^ZF_C);
    goto L_032A;
L_032A:
    CHK(0x032Au);
    z->t+=15; /* sbc hl,bc */
    {uint16_t v_=(uint16_t)(zt_z80_adc16(z,HL,BC,1)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_032C;
L_032C:
    CHK(0x032Cu);
    z->t+=12; /* jr c,$035C */
    if((z->f&ZF_C)) goto L_035C;
    z->t-=5;
    goto L_032E;
L_032E:
    CHK(0x032Eu);
    z->t+=12; /* jr z,$035C */
    if((z->f&ZF_Z)) goto L_035C;
    z->t-=5;
    goto L_0330;
L_0330:
    CHK(0x0330u);
    z->t+=16; /* ld ($02FF),hl */
    zt_z80_wr16(z,0x02FFu,HL);
    goto L_0333;
L_0333:
    CHK(0x0333u);
    z->t+=7; /* ld d,$1F */
    z->d=(uint8_t)(0x1Fu);
    goto L_0335;
L_0335:
    CHK(0x0335u);
    z->t+=13; /* ld a,($02FB) */
    z->a=zt_z80_rd(z,0x02FBu);
    goto L_0338;
L_0338:
    CHK(0x0338u);
    z->t+=4; /* ld e,a */
    z->e=(uint8_t)(z->a);
    goto L_0339;
L_0339:
    CHK(0x0339u);
    z->t+=7; /* add a,$80 */
    zt_z80_alu(z,0,0x80u);
    goto L_033B;
L_033B:
    CHK(0x033Bu);
    z->t+=13; /* ld ($02FB),a */
    zt_z80_wr(z,0x02FBu,z->a);
    goto L_033E;
L_033E:
    CHK(0x033Eu);
    z->t+=16; /* ld hl,($02FC) */
    {uint16_t v_=(uint16_t)(zt_z80_rd16(z,0x02FCu)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0341;
L_0341:
    CHK(0x0341u);
    z->t+=13; /* ld a,($02FE) */
    z->a=zt_z80_rd(z,0x02FEu);
    goto L_0344;
L_0344:
    CHK(0x0344u);
    z->t+=17; /* call $01F9 */
    zt_z80_push(z,0x0347u); goto L_01F9;
L_0347:
    CHK(0x0347u);
    z->t+=16; /* ld hl,($02FC) */
    {uint16_t v_=(uint16_t)(zt_z80_rd16(z,0x02FCu)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_034A;
L_034A:
    CHK(0x034Au);
    z->t+=13; /* ld a,($02FE) */
    z->a=zt_z80_rd(z,0x02FEu);
    goto L_034D;
L_034D:
    CHK(0x034Du);
    z->t+=10; /* ld bc,$0080 */
    {uint16_t v_=(uint16_t)(0x0080u); z->b=(uint8_t)(v_>>8); z->c=(uint8_t)v_;}
    goto L_0350;
L_0350:
    CHK(0x0350u);
    z->t+=11; /* add hl,bc */
    {uint16_t v_=(uint16_t)(zt_z80_add16(z,HL,BC)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0351;
L_0351:
    CHK(0x0351u);
    z->t+=7; /* adc a,$00 */
    zt_z80_alu(z,1,0x00u);
    goto L_0353;
L_0353:
    CHK(0x0353u);
    z->t+=16; /* ld ($02FC),hl */
    zt_z80_wr16(z,0x02FCu,HL);
    goto L_0356;
L_0356:
    CHK(0x0356u);
    z->t+=13; /* ld ($02FE),a */
    zt_z80_wr(z,0x02FEu,z->a);
    goto L_0359;
L_0359:
    CHK(0x0359u);
    z->t+=10; /* jp $03EA */
    goto L_03EA;
L_035C:
    CHK(0x035Cu);
    z->t+=4; /* ld a,l */
    z->a=(uint8_t)(z->l);
    goto L_035D;
L_035D:
    CHK(0x035Du);
    z->t+=7; /* add a,$80 */
    zt_z80_alu(z,0,0x80u);
    goto L_035F;
L_035F:
    CHK(0x035Fu);
    z->t+=4; /* ld c,a */
    z->c=(uint8_t)(z->a);
    goto L_0360;
L_0360:
    CHK(0x0360u);
    z->t+=7; /* ld b,$00 */
    z->b=(uint8_t)(0x00u);
    goto L_0362;
L_0362:
    CHK(0x0362u);
    z->t+=11; /* push bc */
    zt_z80_push(z,BC);
    goto L_0363;
L_0363:
    CHK(0x0363u);
    z->t+=7; /* ld d,$1F */
    z->d=(uint8_t)(0x1Fu);
    goto L_0365;
L_0365:
    CHK(0x0365u);
    z->t+=13; /* ld a,($02FB) */
    z->a=zt_z80_rd(z,0x02FBu);
    goto L_0368;
L_0368:
    CHK(0x0368u);
    z->t+=4; /* ld e,a */
    z->e=(uint8_t)(z->a);
    goto L_0369;
L_0369:
    CHK(0x0369u);
    z->t+=7; /* add a,$80 */
    zt_z80_alu(z,0,0x80u);
    goto L_036B;
L_036B:
    CHK(0x036Bu);
    z->t+=13; /* ld ($02FB),a */
    zt_z80_wr(z,0x02FBu,z->a);
    goto L_036E;
L_036E:
    CHK(0x036Eu);
    z->t+=16; /* ld hl,($02FC) */
    {uint16_t v_=(uint16_t)(zt_z80_rd16(z,0x02FCu)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0371;
L_0371:
    CHK(0x0371u);
    z->t+=13; /* ld a,($02FE) */
    z->a=zt_z80_rd(z,0x02FEu);
    goto L_0374;
L_0374:
    CHK(0x0374u);
    z->t+=17; /* call $01F9 */
    zt_z80_push(z,0x0377u); goto L_01F9;
L_0377:
    CHK(0x0377u);
    z->t+=10; /* pop bc */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->b=(uint8_t)(v_>>8); z->c=(uint8_t)v_;}
    goto L_0378;
L_0378:
    CHK(0x0378u);
    z->t+=13; /* ld a,($0301) */
    z->a=zt_z80_rd(z,0x0301u);
    goto L_037B;
L_037B:
    CHK(0x037Bu);
    z->t+=7; /* cp $05 */
    zt_z80_alu(z,7,0x05u);
    goto L_037D;
L_037D:
    CHK(0x037Du);
    z->t+=10; /* jp nz,$03CC */
    if(!(z->f&ZF_Z)) goto L_03CC;
    goto L_0380;
L_0380:
    CHK(0x0380u);
    z->t+=16; /* ld hl,($02FC) */
    {uint16_t v_=(uint16_t)(zt_z80_rd16(z,0x02FCu)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0383;
L_0383:
    CHK(0x0383u);
    z->t+=13; /* ld a,($02FE) */
    z->a=zt_z80_rd(z,0x02FEu);
    goto L_0386;
L_0386:
    CHK(0x0386u);
    z->t+=11; /* push bc */
    zt_z80_push(z,BC);
    goto L_0387;
L_0387:
    CHK(0x0387u);
    z->t+=11; /* add hl,bc */
    {uint16_t v_=(uint16_t)(zt_z80_add16(z,HL,BC)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0388;
L_0388:
    CHK(0x0388u);
    z->t+=7; /* adc a,$00 */
    zt_z80_alu(z,1,0x00u);
    goto L_038A;
L_038A:
    CHK(0x038Au);
    z->t+=20; /* ld bc,($142B) */
    {uint16_t v_=(uint16_t)(zt_z80_rd16(z,0x142Bu)); z->b=(uint8_t)(v_>>8); z->c=(uint8_t)v_;}
    goto L_038E;
L_038E:
    CHK(0x038Eu);
    z->t+=4; /* scf */
    z->f=(uint8_t)((z->f&(ZF_S|ZF_Z|ZF_P))|ZF_C|(z->a&(ZF_X|ZF_Y)));
    goto L_038F;
L_038F:
    CHK(0x038Fu);
    z->t+=4; /* ccf */
    z->f=(uint8_t)(((z->f&(ZF_S|ZF_Z|ZF_P|ZF_C))|((z->f&ZF_C)?ZF_H:0u)|(z->a&(ZF_X|ZF_Y)))^ZF_C);
    goto L_0390;
L_0390:
    CHK(0x0390u);
    z->t+=15; /* sbc hl,bc */
    {uint16_t v_=(uint16_t)(zt_z80_adc16(z,HL,BC,1)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0392;
L_0392:
    CHK(0x0392u);
    z->t+=7; /* sbc a,$00 */
    zt_z80_alu(z,3,0x00u);
    goto L_0394;
L_0394:
    CHK(0x0394u);
    z->t+=16; /* ld ($02FC),hl */
    zt_z80_wr16(z,0x02FCu,HL);
    goto L_0397;
L_0397:
    CHK(0x0397u);
    z->t+=13; /* ld ($02FE),a */
    zt_z80_wr(z,0x02FEu,z->a);
    goto L_039A;
L_039A:
    CHK(0x039Au);
    z->t+=20; /* ld ($02FF),bc */
    zt_z80_wr16(z,0x02FFu,BC);
    goto L_039E;
L_039E:
    CHK(0x039Eu);
    z->t+=10; /* pop bc */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->b=(uint8_t)(v_>>8); z->c=(uint8_t)v_;}
    goto L_039F;
L_039F:
    CHK(0x039Fu);
    z->t+=7; /* ld a,$80 */
    z->a=(uint8_t)(0x80u);
    goto L_03A1;
L_03A1:
    CHK(0x03A1u);
    z->t+=4; /* sub c */
    zt_z80_alu(z,2,z->c);
    goto L_03A2;
L_03A2:
    CHK(0x03A2u);
    z->t+=4; /* ld c,a */
    z->c=(uint8_t)(z->a);
    goto L_03A3;
L_03A3:
    CHK(0x03A3u);
    z->t+=10; /* jp z,$03EA */
    if((z->f&ZF_Z)) goto L_03EA;
    goto L_03A6;
L_03A6:
    CHK(0x03A6u);
    z->t+=16; /* ld hl,($02FF) */
    {uint16_t v_=(uint16_t)(zt_z80_rd16(z,0x02FFu)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_03A9;
L_03A9:
    CHK(0x03A9u);
    z->t+=4; /* scf */
    z->f=(uint8_t)((z->f&(ZF_S|ZF_Z|ZF_P))|ZF_C|(z->a&(ZF_X|ZF_Y)));
    goto L_03AA;
L_03AA:
    CHK(0x03AAu);
    z->t+=4; /* ccf */
    z->f=(uint8_t)(((z->f&(ZF_S|ZF_Z|ZF_P|ZF_C))|((z->f&ZF_C)?ZF_H:0u)|(z->a&(ZF_X|ZF_Y)))^ZF_C);
    goto L_03AB;
L_03AB:
    CHK(0x03ABu);
    z->t+=15; /* sbc hl,bc */
    {uint16_t v_=(uint16_t)(zt_z80_adc16(z,HL,BC,1)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_03AD;
L_03AD:
    CHK(0x03ADu);
    z->t+=16; /* ld ($02FF),hl */
    zt_z80_wr16(z,0x02FFu,HL);
    goto L_03B0;
L_03B0:
    CHK(0x03B0u);
    z->t+=16; /* ld hl,($02FC) */
    {uint16_t v_=(uint16_t)(zt_z80_rd16(z,0x02FCu)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_03B3;
L_03B3:
    CHK(0x03B3u);
    z->t+=13; /* ld a,($02FE) */
    z->a=zt_z80_rd(z,0x02FEu);
    goto L_03B6;
L_03B6:
    CHK(0x03B6u);
    z->t+=11; /* push bc */
    zt_z80_push(z,BC);
    goto L_03B7;
L_03B7:
    CHK(0x03B7u);
    z->t+=17; /* call $01F9 */
    zt_z80_push(z,0x03BAu); goto L_01F9;
L_03BA:
    CHK(0x03BAu);
    z->t+=10; /* pop bc */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->b=(uint8_t)(v_>>8); z->c=(uint8_t)v_;}
    goto L_03BB;
L_03BB:
    CHK(0x03BBu);
    z->t+=16; /* ld hl,($02FC) */
    {uint16_t v_=(uint16_t)(zt_z80_rd16(z,0x02FCu)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_03BE;
L_03BE:
    CHK(0x03BEu);
    z->t+=13; /* ld a,($02FE) */
    z->a=zt_z80_rd(z,0x02FEu);
    goto L_03C1;
L_03C1:
    CHK(0x03C1u);
    z->t+=11; /* add hl,bc */
    {uint16_t v_=(uint16_t)(zt_z80_add16(z,HL,BC)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_03C2;
L_03C2:
    CHK(0x03C2u);
    z->t+=7; /* adc a,$00 */
    zt_z80_alu(z,1,0x00u);
    goto L_03C4;
L_03C4:
    CHK(0x03C4u);
    z->t+=16; /* ld ($02FC),hl */
    zt_z80_wr16(z,0x02FCu,HL);
    goto L_03C7;
L_03C7:
    CHK(0x03C7u);
    z->t+=13; /* ld ($02FE),a */
    zt_z80_wr(z,0x02FEu,z->a);
    goto L_03CA;
L_03CA:
    CHK(0x03CAu);
    z->t+=12; /* jr $03EA */
    goto L_03EA;
L_03CC:
    CHK(0x03CCu);
    z->t+=7; /* ld a,$C9 */
    z->a=(uint8_t)(0xC9u);
    goto L_03CE;
L_03CE:
    CHK(0x03CEu);
    z->t+=13; /* ld ($02B7),a */
    zt_z80_wr(z,0x02B7u,z->a);
    goto L_03D1;
L_03D1:
    CHK(0x03D1u);
    z->t+=13; /* ld ($0302),a */
    zt_z80_wr(z,0x0302u,z->a);
    goto L_03D4;
L_03D4:
    CHK(0x03D4u);
    z->t+=10; /* ld hl,$4000 */
    {uint16_t v_=(uint16_t)(0x4000u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_03D7;
L_03D7:
    CHK(0x03D7u);
    z->t+=10; /* ld (hl),$2B */
    zt_z80_wr(z,HL,(uint8_t)(0x2Bu));
    goto L_03D9;
L_03D9:
    CHK(0x03D9u);
    z->t+=6; /* inc hl */
    {uint16_t v_=(uint16_t)(HL+1u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_03DA;
L_03DA:
    CHK(0x03DAu);
    z->t+=10; /* ld (hl),$00 */
    zt_z80_wr(z,HL,(uint8_t)(0x00u));
    goto L_03DC;
L_03DC:
    CHK(0x03DCu);
    z->t+=10; /* ld hl,$17B1 */
    {uint16_t v_=(uint16_t)(0x17B1u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_03DF;
L_03DF:
    CHK(0x03DFu);
    z->t+=10; /* ld (hl),$C6 */
    zt_z80_wr(z,HL,(uint8_t)(0xC6u));
    goto L_03E1;
L_03E1:
    CHK(0x03E1u);
    z->t+=6; /* inc hl */
    {uint16_t v_=(uint16_t)(HL+1u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_03E2;
L_03E2:
    CHK(0x03E2u);
    z->t+=6; /* inc hl */
    {uint16_t v_=(uint16_t)(HL+1u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_03E3;
L_03E3:
    CHK(0x03E3u);
    z->t+=6; /* inc hl */
    {uint16_t v_=(uint16_t)(HL+1u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_03E4;
L_03E4:
    CHK(0x03E4u);
    z->t+=6; /* inc hl */
    {uint16_t v_=(uint16_t)(HL+1u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_03E5;
L_03E5:
    CHK(0x03E5u);
    z->t+=10; /* ld (hl),$00 */
    zt_z80_wr(z,HL,(uint8_t)(0x00u));
    goto L_03E7;
L_03E7:
    CHK(0x03E7u);
    z->t+=6; /* inc hl */
    {uint16_t v_=(uint16_t)(HL+1u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_03E8;
L_03E8:
    CHK(0x03E8u);
    z->t+=10; /* ld (hl),$00 */
    zt_z80_wr(z,HL,(uint8_t)(0x00u));
    goto L_03EA;
L_03EA:
    CHK(0x03EAu);
    z->t+=10; /* pop hl */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_03EB;
L_03EB:
    CHK(0x03EBu);
    z->t+=10; /* pop de */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_03EC;
L_03EC:
    CHK(0x03ECu);
    z->t+=10; /* pop bc */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->b=(uint8_t)(v_>>8); z->c=(uint8_t)v_;}
    goto L_03ED;
L_03ED:
    CHK(0x03EDu);
    z->t+=10; /* pop af */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->a=(uint8_t)(v_>>8); z->f=(uint8_t)v_;}
    goto L_03EE;
L_03EE:
    CHK(0x03EEu);
    z->t+=10; /* ret */
    z->pc=zt_z80_pop(z); goto dispatch;
L_03EF:
    CHK(0x03EFu);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x03F2u); goto L_02B7;
L_03F2:
    CHK(0x03F2u);
    z->t+=11; /* push bc */
    zt_z80_push(z,BC);
    goto L_03F3;
L_03F3:
    CHK(0x03F3u);
    z->t+=11; /* push hl */
    zt_z80_push(z,HL);
    goto L_03F4;
L_03F4:
    CHK(0x03F4u);
    z->t+=19; /* ld a,(ix+3) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(3))));
    goto L_03F7;
L_03F7:
    CHK(0x03F7u);
    z->t+=19; /* sub (ix+0) */
    zt_z80_alu(z,2,zt_z80_rd(z,(uint16_t)(z->ix+(0))));
    goto L_03FA;
L_03FA:
    CHK(0x03FAu);
    z->t+=4; /* ld c,a */
    z->c=(uint8_t)(z->a);
    goto L_03FB;
L_03FB:
    CHK(0x03FBu);
    z->t+=19; /* ld a,(ix+4) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(4))));
    goto L_03FE;
L_03FE:
    CHK(0x03FEu);
    z->t+=19; /* sbc a,(ix+1) */
    zt_z80_alu(z,3,zt_z80_rd(z,(uint16_t)(z->ix+(1))));
    goto L_0401;
L_0401:
    CHK(0x0401u);
    z->t+=12; /* jr nz,$042D */
    if(!(z->f&ZF_Z)) goto L_042D;
    z->t-=5;
    goto L_0403;
L_0403:
    CHK(0x0403u);
    z->t+=19; /* ld a,(ix+5) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(5))));
    goto L_0406;
L_0406:
    CHK(0x0406u);
    z->t+=19; /* sbc a,(ix+2) */
    zt_z80_alu(z,3,zt_z80_rd(z,(uint16_t)(z->ix+(2))));
    goto L_0409;
L_0409:
    CHK(0x0409u);
    z->t+=12; /* jr nz,$042D */
    if(!(z->f&ZF_Z)) goto L_042D;
    z->t-=5;
    goto L_040B;
L_040B:
    CHK(0x040Bu);
    z->t+=4; /* ld a,c */
    z->a=(uint8_t)(z->c);
    goto L_040C;
L_040C:
    CHK(0x040Cu);
    z->t+=7; /* cp $10 */
    zt_z80_alu(z,7,0x10u);
    goto L_040E;
L_040E:
    CHK(0x040Eu);
    z->t+=12; /* jr nc,$042D */
    if(!(z->f&ZF_C)) goto L_042D;
    z->t-=5;
    goto L_0410;
L_0410:
    CHK(0x0410u);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x0413u); goto L_02B7;
L_0413:
    CHK(0x0413u);
    z->t+=7; /* ld b,$00 */
    z->b=(uint8_t)(0x00u);
    goto L_0415;
L_0415:
    CHK(0x0415u);
    z->t+=16; /* ld hl,($0454) */
    {uint16_t v_=(uint16_t)(zt_z80_rd16(z,0x0454u)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0418;
L_0418:
    CHK(0x0418u);
    z->t+=11; /* add hl,bc */
    {uint16_t v_=(uint16_t)(zt_z80_add16(z,HL,BC)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0419;
L_0419:
    CHK(0x0419u);
    z->t+=7; /* ld a,(hl) */
    z->a=(uint8_t)(zt_z80_rd(z,HL));
    goto L_041A;
L_041A:
    CHK(0x041Au);
    z->t+=23; /* inc (ix+3) */
    {uint16_t a_=(uint16_t)(z->ix+(3)); zt_z80_wr(z,a_,zt_z80_inc8(z,zt_z80_rd(z,a_)));}
    goto L_041D;
L_041D:
    CHK(0x041Du);
    z->t+=12; /* jr nz,$0427 */
    if(!(z->f&ZF_Z)) goto L_0427;
    z->t-=5;
    goto L_041F;
L_041F:
    CHK(0x041Fu);
    z->t+=23; /* inc (ix+4) */
    {uint16_t a_=(uint16_t)(z->ix+(4)); zt_z80_wr(z,a_,zt_z80_inc8(z,zt_z80_rd(z,a_)));}
    goto L_0422;
L_0422:
    CHK(0x0422u);
    z->t+=12; /* jr nz,$0427 */
    if(!(z->f&ZF_Z)) goto L_0427;
    z->t-=5;
    goto L_0424;
L_0424:
    CHK(0x0424u);
    z->t+=23; /* inc (ix+5) */
    {uint16_t a_=(uint16_t)(z->ix+(5)); zt_z80_wr(z,a_,zt_z80_inc8(z,zt_z80_rd(z,a_)));}
    goto L_0427;
L_0427:
    CHK(0x0427u);
    z->t+=10; /* pop hl */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0428;
L_0428:
    CHK(0x0428u);
    z->t+=10; /* pop bc */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->b=(uint8_t)(v_>>8); z->c=(uint8_t)v_;}
    goto L_0429;
L_0429:
    CHK(0x0429u);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x042Cu); goto L_02B7;
L_042C:
    CHK(0x042Cu);
    z->t+=10; /* ret */
    z->pc=zt_z80_pop(z); goto dispatch;
L_042D:
    CHK(0x042Du);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x0430u); goto L_02B7;
L_0430:
    CHK(0x0430u);
    z->t+=17; /* call $0041 */
    zt_z80_push(z,0x0433u); goto L_0041;
L_0433:
    CHK(0x0433u);
    z->t+=11; /* push de */
    zt_z80_push(z,DE);
    goto L_0434;
L_0434:
    CHK(0x0434u);
    z->t+=20; /* ld de,($0454) */
    {uint16_t v_=(uint16_t)(zt_z80_rd16(z,0x0454u)); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_0438;
L_0438:
    CHK(0x0438u);
    z->t+=19; /* ld l,(ix+3) */
    z->l=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(3))));
    goto L_043B;
L_043B:
    CHK(0x043Bu);
    z->t+=19; /* ld (ix+0),l */
    zt_z80_wr(z,(uint16_t)(z->ix+(0)),z->l);
    goto L_043E;
L_043E:
    CHK(0x043Eu);
    z->t+=19; /* ld h,(ix+4) */
    z->h=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(4))));
    goto L_0441;
L_0441:
    CHK(0x0441u);
    z->t+=19; /* ld (ix+1),h */
    zt_z80_wr(z,(uint16_t)(z->ix+(1)),z->h);
    goto L_0444;
L_0444:
    CHK(0x0444u);
    z->t+=19; /* ld a,(ix+5) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(5))));
    goto L_0447;
L_0447:
    CHK(0x0447u);
    z->t+=19; /* ld (ix+2),a */
    zt_z80_wr(z,(uint16_t)(z->ix+(2)),z->a);
    goto L_044A;
L_044A:
    CHK(0x044Au);
    z->t+=7; /* ld c,$10 */
    z->c=(uint8_t)(0x10u);
    goto L_044C;
L_044C:
    CHK(0x044Cu);
    z->t+=17; /* call $01F9 */
    zt_z80_push(z,0x044Fu); goto L_01F9;
L_044F:
    CHK(0x044Fu);
    z->t+=10; /* pop de */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_0450;
L_0450:
    CHK(0x0450u);
    z->t+=7; /* ld c,$00 */
    z->c=(uint8_t)(0x00u);
    goto L_0452;
L_0452:
    CHK(0x0452u);
    z->t+=12; /* jr $0410 */
    goto L_0410;
L_0458:
    CHK(0x0458u);
    z->t+=14; /* ld ix,$1B80 */
    z->ix=(uint16_t)(0x1B80u);
    goto L_045C;
L_045C:
    CHK(0x045Cu);
    z->t+=10; /* ld hl,$1D80 */
    {uint16_t v_=(uint16_t)(0x1D80u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_045F;
L_045F:
    CHK(0x045Fu);
    z->t+=16; /* ld ($0454),hl */
    zt_z80_wr16(z,0x0454u,HL);
    goto L_0462;
L_0462:
    CHK(0x0462u);
    z->t+=10; /* ld hl,$188A */
    {uint16_t v_=(uint16_t)(0x188Au); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0465;
L_0465:
    CHK(0x0465u);
    z->t+=16; /* ld ($0456),hl */
    zt_z80_wr16(z,0x0456u,HL);
    goto L_0468;
L_0468:
    CHK(0x0468u);
    z->t+=13; /* ld a,($08C2) */
    z->a=zt_z80_rd(z,0x08C2u);
    goto L_046B;
L_046B:
    CHK(0x046Bu);
    z->t+=4; /* ld c,a */
    z->c=(uint8_t)(z->a);
    goto L_046C;
L_046C:
    CHK(0x046Cu);
    z->t+=7; /* ld a,$10 */
    z->a=(uint8_t)(0x10u);
    goto L_046E;
L_046E:
    CHK(0x046Eu);
    z->t+=7; /* ld b,$00 */
    z->b=(uint8_t)(0x00u);
    goto L_0470;
L_0470:
    CHK(0x0470u);
    z->t+=12; /* jr $048C */
    goto L_048C;
L_0472:
    CHK(0x0472u);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x0475u); goto L_02B7;
L_0475:
    CHK(0x0475u);
    z->t+=10; /* ld de,$0020 */
    {uint16_t v_=(uint16_t)(0x0020u); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_0478;
L_0478:
    CHK(0x0478u);
    z->t+=15; /* add ix,de */
    z->ix=(uint16_t)(zt_z80_add16(z,z->ix,DE));
    goto L_047A;
L_047A:
    CHK(0x047Au);
    z->t+=16; /* ld hl,($0454) */
    {uint16_t v_=(uint16_t)(zt_z80_rd16(z,0x0454u)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_047D;
L_047D:
    CHK(0x047Du);
    z->t+=7; /* ld e,$10 */
    z->e=(uint8_t)(0x10u);
    goto L_047F;
L_047F:
    CHK(0x047Fu);
    z->t+=11; /* add hl,de */
    {uint16_t v_=(uint16_t)(zt_z80_add16(z,HL,DE)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0480;
L_0480:
    CHK(0x0480u);
    z->t+=16; /* ld ($0454),hl */
    zt_z80_wr16(z,0x0454u,HL);
    goto L_0483;
L_0483:
    CHK(0x0483u);
    z->t+=16; /* ld hl,($0456) */
    {uint16_t v_=(uint16_t)(zt_z80_rd16(z,0x0456u)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0486;
L_0486:
    CHK(0x0486u);
    z->t+=7; /* ld e,$27 */
    z->e=(uint8_t)(0x27u);
    goto L_0488;
L_0488:
    CHK(0x0488u);
    z->t+=11; /* add hl,de */
    {uint16_t v_=(uint16_t)(zt_z80_add16(z,HL,DE)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0489;
L_0489:
    CHK(0x0489u);
    z->t+=16; /* ld ($0456),hl */
    zt_z80_wr16(z,0x0456u,HL);
    goto L_048C;
L_048C:
    CHK(0x048Cu);
    z->t+=20; /* bit 4,(ix+6) */
    zt_z80_bit(z,4,zt_z80_rd(z,(uint16_t)(z->ix+(6))));
    goto L_0490;
L_0490:
    CHK(0x0490u);
    z->t+=12; /* jr z,$04AF */
    if((z->f&ZF_Z)) goto L_04AF;
    z->t-=5;
    goto L_0492;
L_0492:
    CHK(0x0492u);
    z->t+=20; /* bit 3,(ix+6) */
    zt_z80_bit(z,3,zt_z80_rd(z,(uint16_t)(z->ix+(6))));
    goto L_0496;
L_0496:
    CHK(0x0496u);
    z->t+=12; /* jr nz,$049E */
    if(!(z->f&ZF_Z)) goto L_049E;
    z->t-=5;
    goto L_0498;
L_0498:
    CHK(0x0498u);
    z->t+=8; /* bit 1,c */
    zt_z80_bit(z,1,z->c);
    goto L_049A;
L_049A:
    CHK(0x049Au);
    z->t+=12; /* jr nz,$04A2 */
    if(!(z->f&ZF_Z)) goto L_04A2;
    z->t-=5;
    goto L_049C;
L_049C:
    CHK(0x049Cu);
    z->t+=12; /* jr $04AF */
    goto L_04AF;
L_049E:
    CHK(0x049Eu);
    z->t+=8; /* bit 0,c */
    zt_z80_bit(z,0,z->c);
    goto L_04A0;
L_04A0:
    CHK(0x04A0u);
    z->t+=12; /* jr z,$04AF */
    if((z->f&ZF_Z)) goto L_04AF;
    z->t-=5;
    goto L_04A2;
L_04A2:
    CHK(0x04A2u);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x04A5u); goto L_02B7;
L_04A5:
    CHK(0x04A5u);
    z->t+=11; /* push af */
    zt_z80_push(z,AF);
    goto L_04A6;
L_04A6:
    CHK(0x04A6u);
    z->t+=11; /* push bc */
    zt_z80_push(z,BC);
    goto L_04A7;
L_04A7:
    CHK(0x04A7u);
    z->t+=17; /* call $0302 */
    zt_z80_push(z,0x04AAu); goto L_0302;
L_04AA:
    CHK(0x04AAu);
    z->t+=17; /* call $04B4 */
    zt_z80_push(z,0x04ADu); goto L_04B4;
L_04AD:
    CHK(0x04ADu);
    z->t+=10; /* pop bc */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->b=(uint8_t)(v_>>8); z->c=(uint8_t)v_;}
    goto L_04AE;
L_04AE:
    CHK(0x04AEu);
    z->t+=10; /* pop af */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->a=(uint8_t)(v_>>8); z->f=(uint8_t)v_;}
    goto L_04AF;
L_04AF:
    CHK(0x04AFu);
    z->t+=4; /* inc b */
    z->b=(uint8_t)(zt_z80_inc8(z,z->b));
    goto L_04B0;
L_04B0:
    CHK(0x04B0u);
    z->t+=4; /* dec a */
    z->a=(uint8_t)(zt_z80_dec8(z,z->a));
    goto L_04B1;
L_04B1:
    CHK(0x04B1u);
    z->t+=12; /* jr nz,$0472 */
    if(!(z->f&ZF_Z)) goto L_0472;
    z->t-=5;
    goto L_04B3;
L_04B3:
    CHK(0x04B3u);
    z->t+=10; /* ret */
    z->pc=zt_z80_pop(z); goto dispatch;
L_04B4:
    CHK(0x04B4u);
    z->t+=23; /* inc (ix+7) */
    {uint16_t a_=(uint16_t)(z->ix+(7)); zt_z80_wr(z,a_,zt_z80_inc8(z,zt_z80_rd(z,a_)));}
    goto L_04B7;
L_04B7:
    CHK(0x04B7u);
    z->t+=11; /* ret nz */
    if(!(z->f&ZF_Z)){ z->pc=zt_z80_pop(z); goto dispatch; } z->t-=6;
    goto L_04B8;
L_04B8:
    CHK(0x04B8u);
    z->t+=23; /* inc (ix+8) */
    {uint16_t a_=(uint16_t)(z->ix+(8)); zt_z80_wr(z,a_,zt_z80_inc8(z,zt_z80_rd(z,a_)));}
    goto L_04BB;
L_04BB:
    CHK(0x04BBu);
    z->t+=11; /* ret nz */
    if(!(z->f&ZF_Z)){ z->pc=zt_z80_pop(z); goto dispatch; } z->t-=6;
    goto L_04BC;
L_04BC:
    CHK(0x04BCu);
    z->t+=17; /* call $03EF */
    zt_z80_push(z,0x04BFu); goto L_03EF;
L_04BF:
    CHK(0x04BFu);
    z->t+=8; /* bit 7,a */
    zt_z80_bit(z,7,z->a);
    goto L_04C1;
L_04C1:
    CHK(0x04C1u);
    z->t+=10; /* jp z,$0547 */
    if((z->f&ZF_Z)) goto L_0547;
    goto L_04C4;
L_04C4:
    CHK(0x04C4u);
    z->t+=8; /* bit 6,a */
    zt_z80_bit(z,6,z->a);
    goto L_04C6;
L_04C6:
    CHK(0x04C6u);
    z->t+=12; /* jr z,$0507 */
    if((z->f&ZF_Z)) goto L_0507;
    z->t-=5;
    goto L_04C8;
L_04C8:
    CHK(0x04C8u);
    z->t+=7; /* and $3F */
    zt_z80_alu(z,4,0x3Fu);
    goto L_04CA;
L_04CA:
    CHK(0x04CAu);
    z->t+=4; /* ld e,a */
    z->e=(uint8_t)(z->a);
    goto L_04CB;
L_04CB:
    CHK(0x04CBu);
    z->t+=7; /* ld d,$00 */
    z->d=(uint8_t)(0x00u);
    goto L_04CD;
L_04CD:
    CHK(0x04CDu);
    z->t+=17; /* call $03EF */
    zt_z80_push(z,0x04D0u); goto L_03EF;
L_04D0:
    CHK(0x04D0u);
    z->t+=8; /* bit 7,a */
    zt_z80_bit(z,7,z->a);
    goto L_04D2;
L_04D2:
    CHK(0x04D2u);
    z->t+=12; /* jr z,$04F6 */
    if((z->f&ZF_Z)) goto L_04F6;
    z->t-=5;
    goto L_04D4;
L_04D4:
    CHK(0x04D4u);
    z->t+=8; /* bit 6,a */
    zt_z80_bit(z,6,z->a);
    goto L_04D6;
L_04D6:
    CHK(0x04D6u);
    z->t+=12; /* jr z,$04F6 */
    if((z->f&ZF_Z)) goto L_04F6;
    z->t-=5;
    goto L_04D8;
L_04D8:
    CHK(0x04D8u);
    z->t+=8; /* sla e */
    z->e=(uint8_t)(zt_z80_rot(z,4,z->e));
    goto L_04DA;
L_04DA:
    CHK(0x04DAu);
    z->t+=8; /* rl d */
    z->d=(uint8_t)(zt_z80_rot(z,2,z->d));
    goto L_04DC;
L_04DC:
    CHK(0x04DCu);
    z->t+=8; /* sla e */
    z->e=(uint8_t)(zt_z80_rot(z,4,z->e));
    goto L_04DE;
L_04DE:
    CHK(0x04DEu);
    z->t+=8; /* rl d */
    z->d=(uint8_t)(zt_z80_rot(z,2,z->d));
    goto L_04E0;
L_04E0:
    CHK(0x04E0u);
    z->t+=8; /* sla e */
    z->e=(uint8_t)(zt_z80_rot(z,4,z->e));
    goto L_04E2;
L_04E2:
    CHK(0x04E2u);
    z->t+=8; /* rl d */
    z->d=(uint8_t)(zt_z80_rot(z,2,z->d));
    goto L_04E4;
L_04E4:
    CHK(0x04E4u);
    z->t+=8; /* sla e */
    z->e=(uint8_t)(zt_z80_rot(z,4,z->e));
    goto L_04E6;
L_04E6:
    CHK(0x04E6u);
    z->t+=8; /* rl d */
    z->d=(uint8_t)(zt_z80_rot(z,2,z->d));
    goto L_04E8;
L_04E8:
    CHK(0x04E8u);
    z->t+=8; /* sla e */
    z->e=(uint8_t)(zt_z80_rot(z,4,z->e));
    goto L_04EA;
L_04EA:
    CHK(0x04EAu);
    z->t+=8; /* rl d */
    z->d=(uint8_t)(zt_z80_rot(z,2,z->d));
    goto L_04EC;
L_04EC:
    CHK(0x04ECu);
    z->t+=8; /* sla e */
    z->e=(uint8_t)(zt_z80_rot(z,4,z->e));
    goto L_04EE;
L_04EE:
    CHK(0x04EEu);
    z->t+=8; /* rl d */
    z->d=(uint8_t)(zt_z80_rot(z,2,z->d));
    goto L_04F0;
L_04F0:
    CHK(0x04F0u);
    z->t+=7; /* and $3F */
    zt_z80_alu(z,4,0x3Fu);
    goto L_04F2;
L_04F2:
    CHK(0x04F2u);
    z->t+=4; /* or e */
    zt_z80_alu(z,6,z->e);
    goto L_04F3;
L_04F3:
    CHK(0x04F3u);
    z->t+=4; /* ld e,a */
    z->e=(uint8_t)(z->a);
    goto L_04F4;
L_04F4:
    CHK(0x04F4u);
    z->t+=12; /* jr $04CD */
    goto L_04CD;
L_04F6:
    CHK(0x04F6u);
    z->t+=4; /* ld h,a */
    z->h=(uint8_t)(z->a);
    goto L_04F7;
L_04F7:
    CHK(0x04F7u);
    z->t+=4; /* ld a,e */
    z->a=(uint8_t)(z->e);
    goto L_04F8;
L_04F8:
    CHK(0x04F8u);
    z->t+=4; /* cpl */
    z->a=(uint8_t)~z->a; z->f=(uint8_t)((z->f&(ZF_S|ZF_Z|ZF_P|ZF_C))|ZF_H|ZF_N|(z->a&(ZF_X|ZF_Y)));
    goto L_04F9;
L_04F9:
    CHK(0x04F9u);
    z->t+=4; /* ld e,a */
    z->e=(uint8_t)(z->a);
    goto L_04FA;
L_04FA:
    CHK(0x04FAu);
    z->t+=4; /* ld a,d */
    z->a=(uint8_t)(z->d);
    goto L_04FB;
L_04FB:
    CHK(0x04FBu);
    z->t+=4; /* cpl */
    z->a=(uint8_t)~z->a; z->f=(uint8_t)((z->f&(ZF_S|ZF_Z|ZF_P|ZF_C))|ZF_H|ZF_N|(z->a&(ZF_X|ZF_Y)));
    goto L_04FC;
L_04FC:
    CHK(0x04FCu);
    z->t+=4; /* ld d,a */
    z->d=(uint8_t)(z->a);
    goto L_04FD;
L_04FD:
    CHK(0x04FDu);
    z->t+=6; /* inc de */
    {uint16_t v_=(uint16_t)(DE+1u); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_04FE;
L_04FE:
    CHK(0x04FEu);
    z->t+=19; /* ld (ix+9),e */
    zt_z80_wr(z,(uint16_t)(z->ix+(9)),z->e);
    goto L_0501;
L_0501:
    CHK(0x0501u);
    z->t+=19; /* ld (ix+10),d */
    zt_z80_wr(z,(uint16_t)(z->ix+(10)),z->d);
    goto L_0504;
L_0504:
    CHK(0x0504u);
    z->t+=4; /* ld a,h */
    z->a=(uint8_t)(z->h);
    goto L_0505;
L_0505:
    CHK(0x0505u);
    z->t+=12; /* jr $04BF */
    goto L_04BF;
L_0507:
    CHK(0x0507u);
    z->t+=7; /* and $3F */
    zt_z80_alu(z,4,0x3Fu);
    goto L_0509;
L_0509:
    CHK(0x0509u);
    z->t+=4; /* ld e,a */
    z->e=(uint8_t)(z->a);
    goto L_050A;
L_050A:
    CHK(0x050Au);
    z->t+=7; /* ld d,$00 */
    z->d=(uint8_t)(0x00u);
    goto L_050C;
L_050C:
    CHK(0x050Cu);
    z->t+=17; /* call $03EF */
    zt_z80_push(z,0x050Fu); goto L_03EF;
L_050F:
    CHK(0x050Fu);
    z->t+=8; /* bit 7,a */
    zt_z80_bit(z,7,z->a);
    goto L_0511;
L_0511:
    CHK(0x0511u);
    z->t+=12; /* jr z,$0535 */
    if((z->f&ZF_Z)) goto L_0535;
    z->t-=5;
    goto L_0513;
L_0513:
    CHK(0x0513u);
    z->t+=8; /* bit 6,a */
    zt_z80_bit(z,6,z->a);
    goto L_0515;
L_0515:
    CHK(0x0515u);
    z->t+=12; /* jr nz,$0535 */
    if(!(z->f&ZF_Z)) goto L_0535;
    z->t-=5;
    goto L_0517;
L_0517:
    CHK(0x0517u);
    z->t+=8; /* sla e */
    z->e=(uint8_t)(zt_z80_rot(z,4,z->e));
    goto L_0519;
L_0519:
    CHK(0x0519u);
    z->t+=8; /* rl d */
    z->d=(uint8_t)(zt_z80_rot(z,2,z->d));
    goto L_051B;
L_051B:
    CHK(0x051Bu);
    z->t+=8; /* sla e */
    z->e=(uint8_t)(zt_z80_rot(z,4,z->e));
    goto L_051D;
L_051D:
    CHK(0x051Du);
    z->t+=8; /* rl d */
    z->d=(uint8_t)(zt_z80_rot(z,2,z->d));
    goto L_051F;
L_051F:
    CHK(0x051Fu);
    z->t+=8; /* sla e */
    z->e=(uint8_t)(zt_z80_rot(z,4,z->e));
    goto L_0521;
L_0521:
    CHK(0x0521u);
    z->t+=8; /* rl d */
    z->d=(uint8_t)(zt_z80_rot(z,2,z->d));
    goto L_0523;
L_0523:
    CHK(0x0523u);
    z->t+=8; /* sla e */
    z->e=(uint8_t)(zt_z80_rot(z,4,z->e));
    goto L_0525;
L_0525:
    CHK(0x0525u);
    z->t+=8; /* rl d */
    z->d=(uint8_t)(zt_z80_rot(z,2,z->d));
    goto L_0527;
L_0527:
    CHK(0x0527u);
    z->t+=8; /* sla e */
    z->e=(uint8_t)(zt_z80_rot(z,4,z->e));
    goto L_0529;
L_0529:
    CHK(0x0529u);
    z->t+=8; /* rl d */
    z->d=(uint8_t)(zt_z80_rot(z,2,z->d));
    goto L_052B;
L_052B:
    CHK(0x052Bu);
    z->t+=8; /* sla e */
    z->e=(uint8_t)(zt_z80_rot(z,4,z->e));
    goto L_052D;
L_052D:
    CHK(0x052Du);
    z->t+=8; /* rl d */
    z->d=(uint8_t)(zt_z80_rot(z,2,z->d));
    goto L_052F;
L_052F:
    CHK(0x052Fu);
    z->t+=7; /* and $3F */
    zt_z80_alu(z,4,0x3Fu);
    goto L_0531;
L_0531:
    CHK(0x0531u);
    z->t+=4; /* or e */
    zt_z80_alu(z,6,z->e);
    goto L_0532;
L_0532:
    CHK(0x0532u);
    z->t+=4; /* ld e,a */
    z->e=(uint8_t)(z->a);
    goto L_0533;
L_0533:
    CHK(0x0533u);
    z->t+=12; /* jr $050C */
    goto L_050C;
L_0535:
    CHK(0x0535u);
    z->t+=4; /* ld h,a */
    z->h=(uint8_t)(z->a);
    goto L_0536;
L_0536:
    CHK(0x0536u);
    z->t+=4; /* ld a,e */
    z->a=(uint8_t)(z->e);
    goto L_0537;
L_0537:
    CHK(0x0537u);
    z->t+=4; /* cpl */
    z->a=(uint8_t)~z->a; z->f=(uint8_t)((z->f&(ZF_S|ZF_Z|ZF_P|ZF_C))|ZF_H|ZF_N|(z->a&(ZF_X|ZF_Y)));
    goto L_0538;
L_0538:
    CHK(0x0538u);
    z->t+=4; /* ld e,a */
    z->e=(uint8_t)(z->a);
    goto L_0539;
L_0539:
    CHK(0x0539u);
    z->t+=4; /* ld a,d */
    z->a=(uint8_t)(z->d);
    goto L_053A;
L_053A:
    CHK(0x053Au);
    z->t+=4; /* cpl */
    z->a=(uint8_t)~z->a; z->f=(uint8_t)((z->f&(ZF_S|ZF_Z|ZF_P|ZF_C))|ZF_H|ZF_N|(z->a&(ZF_X|ZF_Y)));
    goto L_053B;
L_053B:
    CHK(0x053Bu);
    z->t+=4; /* ld d,a */
    z->d=(uint8_t)(z->a);
    goto L_053C;
L_053C:
    CHK(0x053Cu);
    z->t+=6; /* inc de */
    {uint16_t v_=(uint16_t)(DE+1u); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_053D;
L_053D:
    CHK(0x053Du);
    z->t+=19; /* ld (ix+11),e */
    zt_z80_wr(z,(uint16_t)(z->ix+(11)),z->e);
    goto L_0540;
L_0540:
    CHK(0x0540u);
    z->t+=19; /* ld (ix+12),d */
    zt_z80_wr(z,(uint16_t)(z->ix+(12)),z->d);
    goto L_0543;
L_0543:
    CHK(0x0543u);
    z->t+=4; /* ld a,h */
    z->a=(uint8_t)(z->h);
    goto L_0544;
L_0544:
    CHK(0x0544u);
    z->t+=10; /* jp $04BF */
    goto L_04BF;
L_0547:
    CHK(0x0547u);
    z->t+=7; /* cp $60 */
    zt_z80_alu(z,7,0x60u);
    goto L_0549;
L_0549:
    CHK(0x0549u);
    z->t+=12; /* jr nc,$0570 */
    if(!(z->f&ZF_C)) goto L_0570;
    z->t-=5;
    goto L_054B;
L_054B:
    CHK(0x054Bu);
    z->t+=20; /* bit 1,(ix+6) */
    zt_z80_bit(z,1,zt_z80_rd(z,(uint16_t)(z->ix+(6))));
    goto L_054F;
L_054F:
    CHK(0x054Fu);
    z->t+=12; /* jr nz,$055B */
    if(!(z->f&ZF_Z)) goto L_055B;
    z->t-=5;
    goto L_0551;
L_0551:
    CHK(0x0551u);
    z->t+=11; /* push bc */
    zt_z80_push(z,BC);
    goto L_0552;
L_0552:
    CHK(0x0552u);
    z->t+=15; /* push ix */
    zt_z80_push(z,z->ix);
    goto L_0554;
L_0554:
    CHK(0x0554u);
    z->t+=4; /* ld c,a */
    z->c=(uint8_t)(z->a);
    goto L_0555;
L_0555:
    CHK(0x0555u);
    z->t+=17; /* call $1208 */
    zt_z80_push(z,0x0558u); goto L_1208;
L_0558:
    CHK(0x0558u);
    z->t+=14; /* pop ix */
    z->ix=(uint16_t)(zt_z80_pop(z));
    goto L_055A;
L_055A:
    CHK(0x055Au);
    z->t+=10; /* pop bc */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->b=(uint8_t)(v_>>8); z->c=(uint8_t)v_;}
    goto L_055B;
L_055B:
    CHK(0x055Bu);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x055Eu); goto L_02B7;
L_055E:
    CHK(0x055Eu);
    z->t+=19; /* ld e,(ix+9) */
    z->e=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(9))));
    goto L_0561;
L_0561:
    CHK(0x0561u);
    z->t+=19; /* ld d,(ix+10) */
    z->d=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(10))));
    goto L_0564;
L_0564:
    CHK(0x0564u);
    z->t+=4; /* ld a,d */
    z->a=(uint8_t)(z->d);
    goto L_0565;
L_0565:
    CHK(0x0565u);
    z->t+=4; /* or e */
    zt_z80_alu(z,6,z->e);
    goto L_0566;
L_0566:
    CHK(0x0566u);
    z->t+=10; /* jp z,$04BC */
    if((z->f&ZF_Z)) goto L_04BC;
    goto L_0569;
L_0569:
    CHK(0x0569u);
    z->t+=19; /* ld (ix+7),e */
    zt_z80_wr(z,(uint16_t)(z->ix+(7)),z->e);
    goto L_056C;
L_056C:
    CHK(0x056Cu);
    z->t+=19; /* ld (ix+8),d */
    zt_z80_wr(z,(uint16_t)(z->ix+(8)),z->d);
    goto L_056F;
L_056F:
    CHK(0x056Fu);
    z->t+=10; /* ret */
    z->pc=zt_z80_pop(z); goto dispatch;
L_0570:
    CHK(0x0570u);
    z->t+=7; /* sub $60 */
    zt_z80_alu(z,2,0x60u);
    goto L_0572;
L_0572:
    CHK(0x0572u);
    z->t+=10; /* jp z,$0606 */
    if((z->f&ZF_Z)) goto L_0606;
    goto L_0575;
L_0575:
    CHK(0x0575u);
    z->t+=4; /* dec a */
    z->a=(uint8_t)(zt_z80_dec8(z,z->a));
    goto L_0576;
L_0576:
    CHK(0x0576u);
    z->t+=10; /* jp z,$0613 */
    if((z->f&ZF_Z)) goto L_0613;
    goto L_0579;
L_0579:
    CHK(0x0579u);
    z->t+=4; /* dec a */
    z->a=(uint8_t)(zt_z80_dec8(z,z->a));
    goto L_057A;
L_057A:
    CHK(0x057Au);
    z->t+=10; /* jp z,$05C0 */
    if((z->f&ZF_Z)) goto L_05C0;
    goto L_057D;
L_057D:
    CHK(0x057Du);
    z->t+=4; /* dec a */
    z->a=(uint8_t)(zt_z80_dec8(z,z->a));
    goto L_057E;
L_057E:
    CHK(0x057Eu);
    z->t+=10; /* jp z,$055B */
    if((z->f&ZF_Z)) goto L_055B;
    goto L_0581;
L_0581:
    CHK(0x0581u);
    z->t+=4; /* dec a */
    z->a=(uint8_t)(zt_z80_dec8(z,z->a));
    goto L_0582;
L_0582:
    CHK(0x0582u);
    z->t+=10; /* jp z,$0621 */
    if((z->f&ZF_Z)) goto L_0621;
    goto L_0585;
L_0585:
    CHK(0x0585u);
    z->t+=4; /* dec a */
    z->a=(uint8_t)(zt_z80_dec8(z,z->a));
    goto L_0586;
L_0586:
    CHK(0x0586u);
    z->t+=10; /* jp z,$064C */
    if((z->f&ZF_Z)) goto L_064C;
    goto L_0589;
L_0589:
    CHK(0x0589u);
    z->t+=4; /* dec a */
    z->a=(uint8_t)(zt_z80_dec8(z,z->a));
    goto L_058A;
L_058A:
    CHK(0x058Au);
    z->t+=10; /* jp z,$05DD */
    if((z->f&ZF_Z)) goto L_05DD;
    goto L_058D;
L_058D:
    CHK(0x058Du);
    z->t+=4; /* dec a */
    z->a=(uint8_t)(zt_z80_dec8(z,z->a));
    goto L_058E;
L_058E:
    CHK(0x058Eu);
    z->t+=10; /* jp z,$05F2 */
    if((z->f&ZF_Z)) goto L_05F2;
    goto L_0591;
L_0591:
    CHK(0x0591u);
    z->t+=4; /* dec a */
    z->a=(uint8_t)(zt_z80_dec8(z,z->a));
    goto L_0592;
L_0592:
    CHK(0x0592u);
    z->t+=10; /* jp z,$068B */
    if((z->f&ZF_Z)) goto L_068B;
    goto L_0595;
L_0595:
    CHK(0x0595u);
    z->t+=4; /* dec a */
    z->a=(uint8_t)(zt_z80_dec8(z,z->a));
    goto L_0596;
L_0596:
    CHK(0x0596u);
    z->t+=10; /* jp z,$0696 */
    if((z->f&ZF_Z)) goto L_0696;
    goto L_0599;
L_0599:
    CHK(0x0599u);
    z->t+=4; /* dec a */
    z->a=(uint8_t)(zt_z80_dec8(z,z->a));
    goto L_059A;
L_059A:
    CHK(0x059Au);
    z->t+=10; /* jp z,$06D3 */
    if((z->f&ZF_Z)) goto L_06D3;
    goto L_059D;
L_059D:
    CHK(0x059Du);
    z->t+=4; /* dec a */
    z->a=(uint8_t)(zt_z80_dec8(z,z->a));
    goto L_059E;
L_059E:
    CHK(0x059Eu);
    z->t+=10; /* jp z,$06DC */
    if((z->f&ZF_Z)) goto L_06DC;
    goto L_05A1;
L_05A1:
    CHK(0x05A1u);
    z->t+=4; /* dec a */
    z->a=(uint8_t)(zt_z80_dec8(z,z->a));
    goto L_05A2;
L_05A2:
    CHK(0x05A2u);
    z->t+=10; /* jp z,$06EB */
    if((z->f&ZF_Z)) goto L_06EB;
    goto L_05A5;
L_05A5:
    CHK(0x05A5u);
    z->t+=4; /* dec a */
    z->a=(uint8_t)(zt_z80_dec8(z,z->a));
    goto L_05A6;
L_05A6:
    CHK(0x05A6u);
    z->t+=10; /* jp z,$070C */
    if((z->f&ZF_Z)) goto L_070C;
    goto L_05A9;
L_05A9:
    CHK(0x05A9u);
    z->t+=4; /* dec a */
    z->a=(uint8_t)(zt_z80_dec8(z,z->a));
    goto L_05AA;
L_05AA:
    CHK(0x05AAu);
    z->t+=10; /* jp z,$0713 */
    if((z->f&ZF_Z)) goto L_0713;
    goto L_05AD;
L_05AD:
    CHK(0x05ADu);
    z->t+=4; /* dec a */
    z->a=(uint8_t)(zt_z80_dec8(z,z->a));
    goto L_05AE;
L_05AE:
    CHK(0x05AEu);
    z->t+=10; /* jp z,$0725 */
    if((z->f&ZF_Z)) goto L_0725;
    goto L_05B1;
L_05B1:
    CHK(0x05B1u);
    z->t+=4; /* dec a */
    z->a=(uint8_t)(zt_z80_dec8(z,z->a));
    goto L_05B2;
L_05B2:
    CHK(0x05B2u);
    z->t+=10; /* jp z,$074B */
    if((z->f&ZF_Z)) goto L_074B;
    goto L_05B5;
L_05B5:
    CHK(0x05B5u);
    z->t+=4; /* dec a */
    z->a=(uint8_t)(zt_z80_dec8(z,z->a));
    goto L_05B6;
L_05B6:
    CHK(0x05B6u);
    z->t+=10; /* jp z,$0752 */
    if((z->f&ZF_Z)) goto L_0752;
    goto L_05B9;
L_05B9:
    CHK(0x05B9u);
    z->t+=4; /* dec a */
    z->a=(uint8_t)(zt_z80_dec8(z,z->a));
    goto L_05BA;
L_05BA:
    CHK(0x05BAu);
    z->t+=10; /* jp z,$07A6 */
    if((z->f&ZF_Z)) goto L_07A6;
    goto L_05BD;
L_05BD:
    CHK(0x05BDu);
    z->t+=10; /* jp $04BC */
    goto L_04BC;
L_05C0:
    CHK(0x05C0u);
    z->t+=17; /* call $03EF */
    zt_z80_push(z,0x05C3u); goto L_03EF;
L_05C3:
    CHK(0x05C3u);
    z->t+=19; /* ld (ix+29),a */
    zt_z80_wr(z,(uint16_t)(z->ix+(29)),z->a);
    goto L_05C6;
L_05C6:
    CHK(0x05C6u);
    z->t+=20; /* bit 6,(ix+6) */
    zt_z80_bit(z,6,zt_z80_rd(z,(uint16_t)(z->ix+(6))));
    goto L_05CA;
L_05CA:
    CHK(0x05CAu);
    z->t+=10; /* jp nz,$055B */
    if(!(z->f&ZF_Z)) goto L_055B;
    goto L_05CD;
L_05CD:
    CHK(0x05CDu);
    z->t+=11; /* push bc */
    zt_z80_push(z,BC);
    goto L_05CE;
L_05CE:
    CHK(0x05CEu);
    z->t+=15; /* push ix */
    zt_z80_push(z,z->ix);
    goto L_05D0;
L_05D0:
    CHK(0x05D0u);
    z->t+=4; /* ld e,b */
    z->e=(uint8_t)(z->b);
    goto L_05D1;
L_05D1:
    CHK(0x05D1u);
    z->t+=19; /* ld c,(ix+29) */
    z->c=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(29))));
    goto L_05D4;
L_05D4:
    CHK(0x05D4u);
    z->t+=17; /* call $0E2F */
    zt_z80_push(z,0x05D7u); goto L_0E2F;
L_05D7:
    CHK(0x05D7u);
    z->t+=14; /* pop ix */
    z->ix=(uint16_t)(zt_z80_pop(z));
    goto L_05D9;
L_05D9:
    CHK(0x05D9u);
    z->t+=10; /* pop bc */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->b=(uint8_t)(v_>>8); z->c=(uint8_t)v_;}
    goto L_05DA;
L_05DA:
    CHK(0x05DAu);
    z->t+=10; /* jp $055B */
    goto L_055B;
L_05DD:
    CHK(0x05DDu);
    z->t+=17; /* call $03EF */
    zt_z80_push(z,0x05E0u); goto L_03EF;
L_05E0:
    CHK(0x05E0u);
    z->t+=4; /* or a */
    zt_z80_alu(z,6,z->a);
    goto L_05E1;
L_05E1:
    CHK(0x05E1u);
    z->t+=10; /* jp nz,$05EB */
    if(!(z->f&ZF_Z)) goto L_05EB;
    goto L_05E4;
L_05E4:
    CHK(0x05E4u);
    z->t+=23; /* res 6,(ix+6) */
    {uint16_t a_=(uint16_t)(z->ix+(6)); uint8_t r_=(uint8_t)(zt_z80_rd(z,a_)&(uint8_t)~(1u<<6)); zt_z80_wr(z,a_,r_); }
    goto L_05E8;
L_05E8:
    CHK(0x05E8u);
    z->t+=10; /* jp $055B */
    goto L_055B;
L_05EB:
    CHK(0x05EBu);
    z->t+=23; /* set 6,(ix+6) */
    {uint16_t a_=(uint16_t)(z->ix+(6)); uint8_t r_=(uint8_t)(zt_z80_rd(z,a_)|(1u<<6)); zt_z80_wr(z,a_,r_); }
    goto L_05EF;
L_05EF:
    CHK(0x05EFu);
    z->t+=10; /* jp $055B */
    goto L_055B;
L_05F2:
    CHK(0x05F2u);
    z->t+=17; /* call $03EF */
    zt_z80_push(z,0x05F5u); goto L_03EF;
L_05F5:
    CHK(0x05F5u);
    z->t+=4; /* or a */
    zt_z80_alu(z,6,z->a);
    goto L_05F6;
L_05F6:
    CHK(0x05F6u);
    z->t+=12; /* jr nz,$05FF */
    if(!(z->f&ZF_Z)) goto L_05FF;
    z->t-=5;
    goto L_05F8;
L_05F8:
    CHK(0x05F8u);
    z->t+=23; /* res 7,(ix+6) */
    {uint16_t a_=(uint16_t)(z->ix+(6)); uint8_t r_=(uint8_t)(zt_z80_rd(z,a_)&(uint8_t)~(1u<<7)); zt_z80_wr(z,a_,r_); }
    goto L_05FC;
L_05FC:
    CHK(0x05FCu);
    z->t+=10; /* jp $055B */
    goto L_055B;
L_05FF:
    CHK(0x05FFu);
    z->t+=23; /* set 7,(ix+6) */
    {uint16_t a_=(uint16_t)(z->ix+(6)); uint8_t r_=(uint8_t)(zt_z80_rd(z,a_)|(1u<<7)); zt_z80_wr(z,a_,r_); }
    goto L_0603;
L_0603:
    CHK(0x0603u);
    z->t+=10; /* jp $055B */
    goto L_055B;
L_0606:
    CHK(0x0606u);
    z->t+=19; /* ld (ix+6),$00 */
    zt_z80_wr(z,(uint16_t)(z->ix+(6)),0x00u);
    goto L_060A;
L_060A:
    CHK(0x060Au);
    z->t+=19; /* ld (ix+11),$00 */
    zt_z80_wr(z,(uint16_t)(z->ix+(11)),0x00u);
    goto L_060E;
L_060E:
    CHK(0x060Eu);
    z->t+=19; /* ld (ix+12),$00 */
    zt_z80_wr(z,(uint16_t)(z->ix+(12)),0x00u);
    goto L_0612;
L_0612:
    CHK(0x0612u);
    z->t+=10; /* ret */
    z->pc=zt_z80_pop(z); goto dispatch;
L_0613:
    CHK(0x0613u);
    z->t+=17; /* call $03EF */
    zt_z80_push(z,0x0616u); goto L_03EF;
L_0616:
    CHK(0x0616u);
    z->t+=19; /* ld (ix+13),a */
    zt_z80_wr(z,(uint16_t)(z->ix+(13)),z->a);
    goto L_0619;
L_0619:
    CHK(0x0619u);
    z->t+=11; /* push bc */
    zt_z80_push(z,BC);
    goto L_061A;
L_061A:
    CHK(0x061Au);
    z->t+=17; /* call $1739 */
    zt_z80_push(z,0x061Du); goto L_1739;
L_061D:
    CHK(0x061Du);
    z->t+=10; /* pop bc */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->b=(uint8_t)(v_>>8); z->c=(uint8_t)v_;}
    goto L_061E;
L_061E:
    CHK(0x061Eu);
    z->t+=10; /* jp $055B */
    goto L_055B;
L_0621:
    CHK(0x0621u);
    z->t+=15; /* push ix */
    zt_z80_push(z,z->ix);
    goto L_0623;
L_0623:
    CHK(0x0623u);
    z->t+=14; /* pop iy */
    z->iy=(uint16_t)(zt_z80_pop(z));
    goto L_0625;
L_0625:
    CHK(0x0625u);
    z->t+=10; /* ld de,$0010 */
    {uint16_t v_=(uint16_t)(0x0010u); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_0628;
L_0628:
    CHK(0x0628u);
    z->t+=15; /* add iy,de */
    z->iy=(uint16_t)(zt_z80_add16(z,z->iy,DE));
    goto L_062A;
L_062A:
    CHK(0x062Au);
    z->t+=10; /* ld de,$0003 */
    {uint16_t v_=(uint16_t)(0x0003u); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_062D;
L_062D:
    CHK(0x062Du);
    z->t+=19; /* ld a,(iy+0) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->iy+(0))));
    goto L_0630;
L_0630:
    CHK(0x0630u);
    z->t+=4; /* or a */
    zt_z80_alu(z,6,z->a);
    goto L_0631;
L_0631:
    CHK(0x0631u);
    z->t+=12; /* jr z,$0637 */
    if((z->f&ZF_Z)) goto L_0637;
    z->t-=5;
    goto L_0633;
L_0633:
    CHK(0x0633u);
    z->t+=15; /* add iy,de */
    z->iy=(uint16_t)(zt_z80_add16(z,z->iy,DE));
    goto L_0635;
L_0635:
    CHK(0x0635u);
    z->t+=12; /* jr $062D */
    goto L_062D;
L_0637:
    CHK(0x0637u);
    z->t+=17; /* call $03EF */
    zt_z80_push(z,0x063Au); goto L_03EF;
L_063A:
    CHK(0x063Au);
    z->t+=19; /* ld (iy+0),a */
    zt_z80_wr(z,(uint16_t)(z->iy+(0)),z->a);
    goto L_063D;
L_063D:
    CHK(0x063Du);
    z->t+=19; /* ld a,(ix+3) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(3))));
    goto L_0640;
L_0640:
    CHK(0x0640u);
    z->t+=19; /* ld (iy+1),a */
    zt_z80_wr(z,(uint16_t)(z->iy+(1)),z->a);
    goto L_0643;
L_0643:
    CHK(0x0643u);
    z->t+=19; /* ld a,(ix+4) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(4))));
    goto L_0646;
L_0646:
    CHK(0x0646u);
    z->t+=19; /* ld (iy+2),a */
    zt_z80_wr(z,(uint16_t)(z->iy+(2)),z->a);
    goto L_0649;
L_0649:
    CHK(0x0649u);
    z->t+=10; /* jp $04BC */
    goto L_04BC;
L_064C:
    CHK(0x064Cu);
    z->t+=15; /* push ix */
    zt_z80_push(z,z->ix);
    goto L_064E;
L_064E:
    CHK(0x064Eu);
    z->t+=14; /* pop iy */
    z->iy=(uint16_t)(zt_z80_pop(z));
    goto L_0650;
L_0650:
    CHK(0x0650u);
    z->t+=10; /* ld de,$0019 */
    {uint16_t v_=(uint16_t)(0x0019u); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_0653;
L_0653:
    CHK(0x0653u);
    z->t+=15; /* add iy,de */
    z->iy=(uint16_t)(zt_z80_add16(z,z->iy,DE));
    goto L_0655;
L_0655:
    CHK(0x0655u);
    z->t+=10; /* ld de,$FFFD */
    {uint16_t v_=(uint16_t)(0xFFFDu); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_0658;
L_0658:
    CHK(0x0658u);
    z->t+=19; /* ld a,(iy+0) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->iy+(0))));
    goto L_065B;
L_065B:
    CHK(0x065Bu);
    z->t+=4; /* or a */
    zt_z80_alu(z,6,z->a);
    goto L_065C;
L_065C:
    CHK(0x065Cu);
    z->t+=12; /* jr nz,$0662 */
    if(!(z->f&ZF_Z)) goto L_0662;
    z->t-=5;
    goto L_065E;
L_065E:
    CHK(0x065Eu);
    z->t+=15; /* add iy,de */
    z->iy=(uint16_t)(zt_z80_add16(z,z->iy,DE));
    goto L_0660;
L_0660:
    CHK(0x0660u);
    z->t+=12; /* jr $0658 */
    goto L_0658;
L_0662:
    CHK(0x0662u);
    z->t+=7; /* cp $7F */
    zt_z80_alu(z,7,0x7Fu);
    goto L_0664;
L_0664:
    CHK(0x0664u);
    z->t+=12; /* jr z,$066D */
    if((z->f&ZF_Z)) goto L_066D;
    z->t-=5;
    goto L_0666;
L_0666:
    CHK(0x0666u);
    z->t+=4; /* dec a */
    z->a=(uint8_t)(zt_z80_dec8(z,z->a));
    goto L_0667;
L_0667:
    CHK(0x0667u);
    z->t+=19; /* ld (iy+0),a */
    zt_z80_wr(z,(uint16_t)(z->iy+(0)),z->a);
    goto L_066A;
L_066A:
    CHK(0x066Au);
    z->t+=10; /* jp z,$04BC */
    if((z->f&ZF_Z)) goto L_04BC;
    goto L_066D;
L_066D:
    CHK(0x066Du);
    z->t+=19; /* ld l,(iy+1) */
    z->l=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->iy+(1))));
    goto L_0670;
L_0670:
    CHK(0x0670u);
    z->t+=19; /* ld e,(ix+3) */
    z->e=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(3))));
    goto L_0673;
L_0673:
    CHK(0x0673u);
    z->t+=19; /* ld (ix+3),l */
    zt_z80_wr(z,(uint16_t)(z->ix+(3)),z->l);
    goto L_0676;
L_0676:
    CHK(0x0676u);
    z->t+=19; /* ld h,(iy+2) */
    z->h=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->iy+(2))));
    goto L_0679;
L_0679:
    CHK(0x0679u);
    z->t+=19; /* ld d,(ix+4) */
    z->d=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(4))));
    goto L_067C;
L_067C:
    CHK(0x067Cu);
    z->t+=19; /* ld (ix+4),h */
    zt_z80_wr(z,(uint16_t)(z->ix+(4)),z->h);
    goto L_067F;
L_067F:
    CHK(0x067Fu);
    z->t+=4; /* scf */
    z->f=(uint8_t)((z->f&(ZF_S|ZF_Z|ZF_P))|ZF_C|(z->a&(ZF_X|ZF_Y)));
    goto L_0680;
L_0680:
    CHK(0x0680u);
    z->t+=4; /* ccf */
    z->f=(uint8_t)(((z->f&(ZF_S|ZF_Z|ZF_P|ZF_C))|((z->f&ZF_C)?ZF_H:0u)|(z->a&(ZF_X|ZF_Y)))^ZF_C);
    goto L_0681;
L_0681:
    CHK(0x0681u);
    z->t+=15; /* sbc hl,de */
    {uint16_t v_=(uint16_t)(zt_z80_adc16(z,HL,DE,1)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0683;
L_0683:
    CHK(0x0683u);
    z->t+=12; /* jr c,$0688 */
    if((z->f&ZF_C)) goto L_0688;
    z->t-=5;
    goto L_0685;
L_0685:
    CHK(0x0685u);
    z->t+=23; /* dec (ix+5) */
    {uint16_t a_=(uint16_t)(z->ix+(5)); zt_z80_wr(z,a_,zt_z80_dec8(z,zt_z80_rd(z,a_)));}
    goto L_0688;
L_0688:
    CHK(0x0688u);
    z->t+=10; /* jp $04BC */
    goto L_04BC;
L_068B:
    CHK(0x068Bu);
    z->t+=17; /* call $03EF */
    zt_z80_push(z,0x068Eu); goto L_03EF;
L_068E:
    CHK(0x068Eu);
    z->t+=7; /* add a,$28 */
    zt_z80_alu(z,0,0x28u);
    goto L_0690;
L_0690:
    CHK(0x0690u);
    z->t+=17; /* call $0E1D */
    zt_z80_push(z,0x0693u); goto L_0E1D;
L_0693:
    CHK(0x0693u);
    z->t+=10; /* jp $055B */
    goto L_055B;
L_0696:
    CHK(0x0696u);
    z->t+=17; /* call $03EF */
    zt_z80_push(z,0x0699u); goto L_03EF;
L_0699:
    CHK(0x0699u);
    z->t+=4; /* ld h,a */
    z->h=(uint8_t)(z->a);
    goto L_069A;
L_069A:
    CHK(0x069Au);
    z->t+=7; /* ld l,$10 */
    z->l=(uint8_t)(0x10u);
    goto L_069C;
L_069C:
    CHK(0x069Cu);
    z->t+=14; /* ld iy,$1B80 */
    z->iy=(uint16_t)(0x1B80u);
    goto L_06A0;
L_06A0:
    CHK(0x06A0u);
    z->t+=10; /* ld de,$0020 */
    {uint16_t v_=(uint16_t)(0x0020u); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_06A3;
L_06A3:
    CHK(0x06A3u);
    z->t+=20; /* bit 0,(iy+6) */
    zt_z80_bit(z,0,zt_z80_rd(z,(uint16_t)(z->iy+(6))));
    goto L_06A7;
L_06A7:
    CHK(0x06A7u);
    z->t+=12; /* jr z,$06B9 */
    if((z->f&ZF_Z)) goto L_06B9;
    z->t-=5;
    goto L_06A9;
L_06A9:
    CHK(0x06A9u);
    z->t+=19; /* ld a,(iy+14) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->iy+(14))));
    goto L_06AC;
L_06AC:
    CHK(0x06ACu);
    z->t+=19; /* cp (ix+14) */
    zt_z80_alu(z,7,zt_z80_rd(z,(uint16_t)(z->ix+(14))));
    goto L_06AF;
L_06AF:
    CHK(0x06AFu);
    z->t+=12; /* jr nz,$06B9 */
    if(!(z->f&ZF_Z)) goto L_06B9;
    z->t-=5;
    goto L_06B1;
L_06B1:
    CHK(0x06B1u);
    z->t+=4; /* ld a,h */
    z->a=(uint8_t)(z->h);
    goto L_06B2;
L_06B2:
    CHK(0x06B2u);
    z->t+=7; /* and $0F */
    zt_z80_alu(z,4,0x0Fu);
    goto L_06B4;
L_06B4:
    CHK(0x06B4u);
    z->t+=19; /* cp (iy+15) */
    zt_z80_alu(z,7,zt_z80_rd(z,(uint16_t)(z->iy+(15))));
    goto L_06B7;
L_06B7:
    CHK(0x06B7u);
    z->t+=12; /* jr z,$06C1 */
    if((z->f&ZF_Z)) goto L_06C1;
    z->t-=5;
    goto L_06B9;
L_06B9:
    CHK(0x06B9u);
    z->t+=4; /* dec l */
    z->l=(uint8_t)(zt_z80_dec8(z,z->l));
    goto L_06BA;
L_06BA:
    CHK(0x06BAu);
    z->t+=10; /* jp z,$055B */
    if((z->f&ZF_Z)) goto L_055B;
    goto L_06BD;
L_06BD:
    CHK(0x06BDu);
    z->t+=15; /* add iy,de */
    z->iy=(uint16_t)(zt_z80_add16(z,z->iy,DE));
    goto L_06BF;
L_06BF:
    CHK(0x06BFu);
    z->t+=12; /* jr $06A3 */
    goto L_06A3;
L_06C1:
    CHK(0x06C1u);
    z->t+=8; /* bit 4,h */
    zt_z80_bit(z,4,z->h);
    goto L_06C3;
L_06C3:
    CHK(0x06C3u);
    z->t+=12; /* jr nz,$06CC */
    if(!(z->f&ZF_Z)) goto L_06CC;
    z->t-=5;
    goto L_06C5;
L_06C5:
    CHK(0x06C5u);
    z->t+=23; /* set 1,(iy+6) */
    {uint16_t a_=(uint16_t)(z->iy+(6)); uint8_t r_=(uint8_t)(zt_z80_rd(z,a_)|(1u<<1)); zt_z80_wr(z,a_,r_); }
    goto L_06C9;
L_06C9:
    CHK(0x06C9u);
    z->t+=10; /* jp $055B */
    goto L_055B;
L_06CC:
    CHK(0x06CCu);
    z->t+=23; /* res 1,(iy+6) */
    {uint16_t a_=(uint16_t)(z->iy+(6)); uint8_t r_=(uint8_t)(zt_z80_rd(z,a_)&(uint8_t)~(1u<<1)); zt_z80_wr(z,a_,r_); }
    goto L_06D0;
L_06D0:
    CHK(0x06D0u);
    z->t+=10; /* jp $055B */
    goto L_055B;
L_06D3:
    CHK(0x06D3u);
    z->t+=17; /* call $03EF */
    zt_z80_push(z,0x06D6u); goto L_03EF;
L_06D6:
    CHK(0x06D6u);
    z->t+=19; /* ld (ix+28),a */
    zt_z80_wr(z,(uint16_t)(z->ix+(28)),z->a);
    goto L_06D9;
L_06D9:
    CHK(0x06D9u);
    z->t+=10; /* jp $055B */
    goto L_055B;
L_06DC:
    CHK(0x06DCu);
    z->t+=17; /* call $03EF */
    zt_z80_push(z,0x06DFu); goto L_03EF;
L_06DF:
    CHK(0x06DFu);
    z->t+=15; /* push ix */
    zt_z80_push(z,z->ix);
    goto L_06E1;
L_06E1:
    CHK(0x06E1u);
    z->t+=11; /* push bc */
    zt_z80_push(z,BC);
    goto L_06E2;
L_06E2:
    CHK(0x06E2u);
    z->t+=17; /* call $0BDF */
    zt_z80_push(z,0x06E5u); goto L_0BDF;
L_06E5:
    CHK(0x06E5u);
    z->t+=10; /* pop bc */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->b=(uint8_t)(v_>>8); z->c=(uint8_t)v_;}
    goto L_06E6;
L_06E6:
    CHK(0x06E6u);
    z->t+=14; /* pop ix */
    z->ix=(uint16_t)(zt_z80_pop(z));
    goto L_06E8;
L_06E8:
    CHK(0x06E8u);
    z->t+=10; /* jp $055B */
    goto L_055B;
L_06EB:
    CHK(0x06EBu);
    z->t+=14; /* ld iy,$0F78 */
    z->iy=(uint16_t)(0x0F78u);
    goto L_06EF;
L_06EF:
    CHK(0x06EFu);
    z->t+=4; /* ld e,b */
    z->e=(uint8_t)(z->b);
    goto L_06F0;
L_06F0:
    CHK(0x06F0u);
    z->t+=7; /* ld d,$00 */
    z->d=(uint8_t)(0x00u);
    goto L_06F2;
L_06F2:
    CHK(0x06F2u);
    z->t+=15; /* add iy,de */
    z->iy=(uint16_t)(zt_z80_add16(z,z->iy,DE));
    goto L_06F4;
L_06F4:
    CHK(0x06F4u);
    z->t+=17; /* call $03EF */
    zt_z80_push(z,0x06F7u); goto L_03EF;
L_06F7:
    CHK(0x06F7u);
    z->t+=19; /* ld (iy+0),a */
    zt_z80_wr(z,(uint16_t)(z->iy+(0)),z->a);
    goto L_06FA;
L_06FA:
    CHK(0x06FAu);
    z->t+=17; /* call $03EF */
    zt_z80_push(z,0x06FDu); goto L_03EF;
L_06FD:
    CHK(0x06FDu);
    z->t+=19; /* ld (iy+16),a */
    zt_z80_wr(z,(uint16_t)(z->iy+(16)),z->a);
    goto L_0700;
L_0700:
    CHK(0x0700u);
    z->t+=23; /* set 0,(iy+64) */
    {uint16_t a_=(uint16_t)(z->iy+(64)); uint8_t r_=(uint8_t)(zt_z80_rd(z,a_)|(1u<<0)); zt_z80_wr(z,a_,r_); }
    goto L_0704;
L_0704:
    CHK(0x0704u);
    z->t+=7; /* ld a,$01 */
    z->a=(uint8_t)(0x01u);
    goto L_0706;
L_0706:
    CHK(0x0706u);
    z->t+=13; /* ld ($0F77),a */
    zt_z80_wr(z,0x0F77u,z->a);
    goto L_0709;
L_0709:
    CHK(0x0709u);
    z->t+=10; /* jp $055B */
    goto L_055B;
L_070C:
    CHK(0x070Cu);
    z->t+=23; /* set 3,(ix+6) */
    {uint16_t a_=(uint16_t)(z->ix+(6)); uint8_t r_=(uint8_t)(zt_z80_rd(z,a_)|(1u<<3)); zt_z80_wr(z,a_,r_); }
    goto L_0710;
L_0710:
    CHK(0x0710u);
    z->t+=10; /* jp $055B */
    goto L_055B;
L_0713:
    CHK(0x0713u);
    z->t+=17; /* call $03EF */
    zt_z80_push(z,0x0716u); goto L_03EF;
L_0716:
    CHK(0x0716u);
    z->t+=4; /* ld d,a */
    z->d=(uint8_t)(z->a);
    goto L_0717;
L_0717:
    CHK(0x0717u);
    z->t+=16; /* ld hl,($0456) */
    {uint16_t v_=(uint16_t)(zt_z80_rd16(z,0x0456u)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_071A;
L_071A:
    CHK(0x071Au);
    z->t+=7; /* ld a,(hl) */
    z->a=(uint8_t)(zt_z80_rd(z,HL));
    goto L_071B;
L_071B:
    CHK(0x071Bu);
    z->t+=7; /* cp $01 */
    zt_z80_alu(z,7,0x01u);
    goto L_071D;
L_071D:
    CHK(0x071Du);
    z->t+=10; /* jp nz,$055B */
    if(!(z->f&ZF_Z)) goto L_055B;
    goto L_0720;
L_0720:
    CHK(0x0720u);
    z->t+=6; /* inc hl */
    {uint16_t v_=(uint16_t)(HL+1u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0721;
L_0721:
    CHK(0x0721u);
    z->t+=7; /* ld (hl),d */
    zt_z80_wr(z,HL,(uint8_t)(z->d));
    goto L_0722;
L_0722:
    CHK(0x0722u);
    z->t+=10; /* jp $055B */
    goto L_055B;
L_0725:
    CHK(0x0725u);
    z->t+=17; /* call $03EF */
    zt_z80_push(z,0x0728u); goto L_03EF;
L_0728:
    CHK(0x0728u);
    z->t+=4; /* ld l,a */
    z->l=(uint8_t)(z->a);
    goto L_0729;
L_0729:
    CHK(0x0729u);
    z->t+=17; /* call $03EF */
    zt_z80_push(z,0x072Cu); goto L_03EF;
L_072C:
    CHK(0x072Cu);
    z->t+=4; /* ld h,a */
    z->h=(uint8_t)(z->a);
    goto L_072D;
L_072D:
    CHK(0x072Du);
    z->t+=4; /* rla */
    {unsigned c_=z->a>>7; z->a=(uint8_t)((z->a<<1)|(z->f&ZF_C)); z->f=(uint8_t)((z->f&(ZF_S|ZF_Z|ZF_P))|(z->a&(ZF_X|ZF_Y))|c_);}
    goto L_072E;
L_072E:
    CHK(0x072Eu);
    z->t+=7; /* ld a,$00 */
    z->a=(uint8_t)(0x00u);
    goto L_0730;
L_0730:
    CHK(0x0730u);
    z->t+=7; /* sbc a,$00 */
    zt_z80_alu(z,3,0x00u);
    goto L_0732;
L_0732:
    CHK(0x0732u);
    z->t+=4; /* ld d,a */
    z->d=(uint8_t)(z->a);
    goto L_0733;
L_0733:
    CHK(0x0733u);
    z->t+=19; /* ld a,(ix+3) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(3))));
    goto L_0736;
L_0736:
    CHK(0x0736u);
    z->t+=4; /* add a,l */
    zt_z80_alu(z,0,z->l);
    goto L_0737;
L_0737:
    CHK(0x0737u);
    z->t+=19; /* ld (ix+3),a */
    zt_z80_wr(z,(uint16_t)(z->ix+(3)),z->a);
    goto L_073A;
L_073A:
    CHK(0x073Au);
    z->t+=19; /* ld a,(ix+4) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(4))));
    goto L_073D;
L_073D:
    CHK(0x073Du);
    z->t+=4; /* adc a,h */
    zt_z80_alu(z,1,z->h);
    goto L_073E;
L_073E:
    CHK(0x073Eu);
    z->t+=19; /* ld (ix+4),a */
    zt_z80_wr(z,(uint16_t)(z->ix+(4)),z->a);
    goto L_0741;
L_0741:
    CHK(0x0741u);
    z->t+=19; /* ld a,(ix+5) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(5))));
    goto L_0744;
L_0744:
    CHK(0x0744u);
    z->t+=4; /* adc a,d */
    zt_z80_alu(z,1,z->d);
    goto L_0745;
L_0745:
    CHK(0x0745u);
    z->t+=19; /* ld (ix+5),a */
    zt_z80_wr(z,(uint16_t)(z->ix+(5)),z->a);
    goto L_0748;
L_0748:
    CHK(0x0748u);
    z->t+=10; /* jp $04BC */
    goto L_04BC;
L_074B:
    CHK(0x074Bu);
    z->t+=17; /* call $0798 */
    zt_z80_push(z,0x074Eu); goto L_0798;
L_074E:
    CHK(0x074Eu);
    z->t+=7; /* ld (hl),a */
    zt_z80_wr(z,HL,(uint8_t)(z->a));
    goto L_074F;
L_074F:
    CHK(0x074Fu);
    z->t+=10; /* jp $055B */
    goto L_055B;
L_0752:
    CHK(0x0752u);
    z->t+=17; /* call $0798 */
    zt_z80_push(z,0x0755u); goto L_0798;
L_0755:
    CHK(0x0755u);
    z->t+=4; /* ld d,a */
    z->d=(uint8_t)(z->a);
    goto L_0756;
L_0756:
    CHK(0x0756u);
    z->t+=17; /* call $03EF */
    zt_z80_push(z,0x0759u); goto L_03EF;
L_0759:
    CHK(0x0759u);
    z->t+=4; /* dec d */
    z->d=(uint8_t)(zt_z80_dec8(z,z->d));
    goto L_075A;
L_075A:
    CHK(0x075Au);
    z->t+=12; /* jr nz,$0761 */
    if(!(z->f&ZF_Z)) goto L_0761;
    z->t-=5;
    goto L_075C;
L_075C:
    CHK(0x075Cu);
    z->t+=7; /* cp (hl) */
    zt_z80_alu(z,7,zt_z80_rd(z,HL));
    goto L_075D;
L_075D:
    CHK(0x075Du);
    z->t+=12; /* jr nz,$0792 */
    if(!(z->f&ZF_Z)) goto L_0792;
    z->t-=5;
    goto L_075F;
L_075F:
    CHK(0x075Fu);
    z->t+=12; /* jr $0788 */
    goto L_0788;
L_0761:
    CHK(0x0761u);
    z->t+=4; /* dec d */
    z->d=(uint8_t)(zt_z80_dec8(z,z->d));
    goto L_0762;
L_0762:
    CHK(0x0762u);
    z->t+=12; /* jr nz,$0769 */
    if(!(z->f&ZF_Z)) goto L_0769;
    z->t-=5;
    goto L_0764;
L_0764:
    CHK(0x0764u);
    z->t+=7; /* cp (hl) */
    zt_z80_alu(z,7,zt_z80_rd(z,HL));
    goto L_0765;
L_0765:
    CHK(0x0765u);
    z->t+=12; /* jr c,$0792 */
    if((z->f&ZF_C)) goto L_0792;
    z->t-=5;
    goto L_0767;
L_0767:
    CHK(0x0767u);
    z->t+=12; /* jr $0788 */
    goto L_0788;
L_0769:
    CHK(0x0769u);
    z->t+=4; /* dec d */
    z->d=(uint8_t)(zt_z80_dec8(z,z->d));
    goto L_076A;
L_076A:
    CHK(0x076Au);
    z->t+=12; /* jr nz,$0773 */
    if(!(z->f&ZF_Z)) goto L_0773;
    z->t-=5;
    goto L_076C;
L_076C:
    CHK(0x076Cu);
    z->t+=7; /* cp (hl) */
    zt_z80_alu(z,7,zt_z80_rd(z,HL));
    goto L_076D;
L_076D:
    CHK(0x076Du);
    z->t+=12; /* jr c,$0792 */
    if((z->f&ZF_C)) goto L_0792;
    z->t-=5;
    goto L_076F;
L_076F:
    CHK(0x076Fu);
    z->t+=12; /* jr z,$0792 */
    if((z->f&ZF_Z)) goto L_0792;
    z->t-=5;
    goto L_0771;
L_0771:
    CHK(0x0771u);
    z->t+=12; /* jr $0788 */
    goto L_0788;
L_0773:
    CHK(0x0773u);
    z->t+=4; /* dec d */
    z->d=(uint8_t)(zt_z80_dec8(z,z->d));
    goto L_0774;
L_0774:
    CHK(0x0774u);
    z->t+=12; /* jr nz,$077D */
    if(!(z->f&ZF_Z)) goto L_077D;
    z->t-=5;
    goto L_0776;
L_0776:
    CHK(0x0776u);
    z->t+=7; /* cp (hl) */
    zt_z80_alu(z,7,zt_z80_rd(z,HL));
    goto L_0777;
L_0777:
    CHK(0x0777u);
    z->t+=12; /* jr c,$0788 */
    if((z->f&ZF_C)) goto L_0788;
    z->t-=5;
    goto L_0779;
L_0779:
    CHK(0x0779u);
    z->t+=12; /* jr z,$0788 */
    if((z->f&ZF_Z)) goto L_0788;
    z->t-=5;
    goto L_077B;
L_077B:
    CHK(0x077Bu);
    z->t+=12; /* jr $0792 */
    goto L_0792;
L_077D:
    CHK(0x077Du);
    z->t+=4; /* dec d */
    z->d=(uint8_t)(zt_z80_dec8(z,z->d));
    goto L_077E;
L_077E:
    CHK(0x077Eu);
    z->t+=12; /* jr nz,$0785 */
    if(!(z->f&ZF_Z)) goto L_0785;
    z->t-=5;
    goto L_0780;
L_0780:
    CHK(0x0780u);
    z->t+=7; /* cp (hl) */
    zt_z80_alu(z,7,zt_z80_rd(z,HL));
    goto L_0781;
L_0781:
    CHK(0x0781u);
    z->t+=12; /* jr nc,$0792 */
    if(!(z->f&ZF_C)) goto L_0792;
    z->t-=5;
    goto L_0783;
L_0783:
    CHK(0x0783u);
    z->t+=12; /* jr $0788 */
    goto L_0788;
L_0785:
    CHK(0x0785u);
    z->t+=7; /* cp (hl) */
    zt_z80_alu(z,7,zt_z80_rd(z,HL));
    goto L_0786;
L_0786:
    CHK(0x0786u);
    z->t+=12; /* jr z,$0792 */
    if((z->f&ZF_Z)) goto L_0792;
    z->t-=5;
    goto L_0788;
L_0788:
    CHK(0x0788u);
    z->t+=17; /* call $03EF */
    zt_z80_push(z,0x078Bu); goto L_03EF;
L_078B:
    CHK(0x078Bu);
    z->t+=4; /* ld l,a */
    z->l=(uint8_t)(z->a);
    goto L_078C;
L_078C:
    CHK(0x078Cu);
    z->t+=7; /* ld h,$00 */
    z->h=(uint8_t)(0x00u);
    goto L_078E;
L_078E:
    CHK(0x078Eu);
    z->t+=7; /* ld d,$00 */
    z->d=(uint8_t)(0x00u);
    goto L_0790;
L_0790:
    CHK(0x0790u);
    z->t+=12; /* jr $0733 */
    goto L_0733;
L_0792:
    CHK(0x0792u);
    z->t+=17; /* call $03EF */
    zt_z80_push(z,0x0795u); goto L_03EF;
L_0795:
    CHK(0x0795u);
    z->t+=10; /* jp $04BC */
    goto L_04BC;
L_0798:
    CHK(0x0798u);
    z->t+=17; /* call $03EF */
    zt_z80_push(z,0x079Bu); goto L_03EF;
L_079B:
    CHK(0x079Bu);
    z->t+=4; /* ld e,a */
    z->e=(uint8_t)(z->a);
    goto L_079C;
L_079C:
    CHK(0x079Cu);
    z->t+=7; /* ld d,$00 */
    z->d=(uint8_t)(0x00u);
    goto L_079E;
L_079E:
    CHK(0x079Eu);
    z->t+=10; /* ld hl,$1B22 */
    {uint16_t v_=(uint16_t)(0x1B22u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_07A1;
L_07A1:
    CHK(0x07A1u);
    z->t+=11; /* add hl,de */
    {uint16_t v_=(uint16_t)(zt_z80_add16(z,HL,DE)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_07A2;
L_07A2:
    CHK(0x07A2u);
    z->t+=17; /* call $03EF */
    zt_z80_push(z,0x07A5u); goto L_03EF;
L_07A5:
    CHK(0x07A5u);
    z->t+=10; /* ret */
    z->pc=zt_z80_pop(z); goto dispatch;
L_07A6:
    CHK(0x07A6u);
    z->t+=17; /* call $03EF */
    zt_z80_push(z,0x07A9u); goto L_03EF;
L_07A9:
    CHK(0x07A9u);
    z->t+=4; /* ld d,a */
    z->d=(uint8_t)(z->a);
    goto L_07AA;
L_07AA:
    CHK(0x07AAu);
    z->t+=17; /* call $03EF */
    zt_z80_push(z,0x07ADu); goto L_03EF;
L_07AD:
    CHK(0x07ADu);
    z->t+=4; /* ld e,a */
    z->e=(uint8_t)(z->a);
    goto L_07AE;
L_07AE:
    CHK(0x07AEu);
    z->t+=4; /* ld a,d */
    z->a=(uint8_t)(z->d);
    goto L_07AF;
L_07AF:
    CHK(0x07AFu);
    z->t+=7; /* cp $00 */
    zt_z80_alu(z,7,0x00u);
    goto L_07B1;
L_07B1:
    CHK(0x07B1u);
    z->t+=10; /* jp z,$07DB */
    if((z->f&ZF_Z)) goto L_07DB;
    goto L_07B4;
L_07B4:
    CHK(0x07B4u);
    z->t+=7; /* cp $01 */
    zt_z80_alu(z,7,0x01u);
    goto L_07B6;
L_07B6:
    CHK(0x07B6u);
    z->t+=10; /* jp z,$07E8 */
    if((z->f&ZF_Z)) goto L_07E8;
    goto L_07B9;
L_07B9:
    CHK(0x07B9u);
    z->t+=7; /* cp $02 */
    zt_z80_alu(z,7,0x02u);
    goto L_07BB;
L_07BB:
    CHK(0x07BBu);
    z->t+=10; /* jp z,$07FA */
    if((z->f&ZF_Z)) goto L_07FA;
    goto L_07BE;
L_07BE:
    CHK(0x07BEu);
    z->t+=7; /* cp $03 */
    zt_z80_alu(z,7,0x03u);
    goto L_07C0;
L_07C0:
    CHK(0x07C0u);
    z->t+=10; /* jp z,$07F5 */
    if((z->f&ZF_Z)) goto L_07F5;
    goto L_07C3;
L_07C3:
    CHK(0x07C3u);
    z->t+=7; /* cp $04 */
    zt_z80_alu(z,7,0x04u);
    goto L_07C5;
L_07C5:
    CHK(0x07C5u);
    z->t+=12; /* jr z,$07CE */
    if((z->f&ZF_Z)) goto L_07CE;
    z->t-=5;
    goto L_07C7;
L_07C7:
    CHK(0x07C7u);
    z->t+=7; /* cp $05 */
    zt_z80_alu(z,7,0x05u);
    goto L_07C9;
L_07C9:
    CHK(0x07C9u);
    z->t+=12; /* jr z,$07D5 */
    if((z->f&ZF_Z)) goto L_07D5;
    z->t-=5;
    goto L_07CB;
L_07CB:
    CHK(0x07CBu);
    z->t+=10; /* jp $055B */
    goto L_055B;
L_07CE:
    CHK(0x07CEu);
    z->t+=4; /* ld a,e */
    z->a=(uint8_t)(z->e);
    goto L_07CF;
L_07CF:
    CHK(0x07CFu);
    z->t+=13; /* ld ($15D1),a */
    zt_z80_wr(z,0x15D1u,z->a);
    goto L_07D2;
L_07D2:
    CHK(0x07D2u);
    z->t+=10; /* jp $055B */
    goto L_055B;
L_07D5:
    CHK(0x07D5u);
    z->t+=19; /* ld (ix+30),e */
    zt_z80_wr(z,(uint16_t)(z->ix+(30)),z->e);
    goto L_07D8;
L_07D8:
    CHK(0x07D8u);
    z->t+=10; /* jp $055B */
    goto L_055B;
L_07DB:
    CHK(0x07DBu);
    z->t+=15; /* push ix */
    zt_z80_push(z,z->ix);
    goto L_07DD;
L_07DD:
    CHK(0x07DDu);
    z->t+=11; /* push bc */
    zt_z80_push(z,BC);
    goto L_07DE;
L_07DE:
    CHK(0x07DEu);
    z->t+=4; /* ld a,e */
    z->a=(uint8_t)(z->e);
    goto L_07DF;
L_07DF:
    CHK(0x07DFu);
    z->t+=17; /* call $0CA0 */
    zt_z80_push(z,0x07E2u); goto L_0CA0;
L_07E2:
    CHK(0x07E2u);
    z->t+=10; /* pop bc */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->b=(uint8_t)(v_>>8); z->c=(uint8_t)v_;}
    goto L_07E3;
L_07E3:
    CHK(0x07E3u);
    z->t+=14; /* pop ix */
    z->ix=(uint16_t)(zt_z80_pop(z));
    goto L_07E5;
L_07E5:
    CHK(0x07E5u);
    z->t+=10; /* jp $055B */
    goto L_055B;
L_07E8:
    CHK(0x07E8u);
    z->t+=4; /* ld a,e */
    z->a=(uint8_t)(z->e);
    goto L_07E9;
L_07E9:
    CHK(0x07E9u);
    z->t+=15; /* push ix */
    zt_z80_push(z,z->ix);
    goto L_07EB;
L_07EB:
    CHK(0x07EBu);
    z->t+=11; /* push bc */
    zt_z80_push(z,BC);
    goto L_07EC;
L_07EC:
    CHK(0x07ECu);
    z->t+=17; /* call $0CD3 */
    zt_z80_push(z,0x07EFu); goto L_0CD3;
L_07EF:
    CHK(0x07EFu);
    z->t+=10; /* pop bc */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->b=(uint8_t)(v_>>8); z->c=(uint8_t)v_;}
    goto L_07F0;
L_07F0:
    CHK(0x07F0u);
    z->t+=14; /* pop ix */
    z->ix=(uint16_t)(zt_z80_pop(z));
    goto L_07F2;
L_07F2:
    CHK(0x07F2u);
    z->t+=10; /* jp $055B */
    goto L_055B;
L_07F5:
    CHK(0x07F5u);
    z->t+=13; /* ld a,($1B22) */
    z->a=zt_z80_rd(z,0x1B22u);
    goto L_07F8;
L_07F8:
    CHK(0x07F8u);
    z->t+=12; /* jr $07E9 */
    goto L_07E9;
L_07FA:
    CHK(0x07FAu);
    z->t+=15; /* push ix */
    zt_z80_push(z,z->ix);
    goto L_07FC;
L_07FC:
    CHK(0x07FCu);
    z->t+=11; /* push bc */
    zt_z80_push(z,BC);
    goto L_07FD;
L_07FD:
    CHK(0x07FDu);
    z->t+=17; /* call $0B89 */
    zt_z80_push(z,0x0800u); goto L_0B89;
L_0800:
    CHK(0x0800u);
    z->t+=10; /* pop bc */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->b=(uint8_t)(v_>>8); z->c=(uint8_t)v_;}
    goto L_0801;
L_0801:
    CHK(0x0801u);
    z->t+=14; /* pop ix */
    z->ix=(uint16_t)(zt_z80_pop(z));
    goto L_0803;
L_0803:
    CHK(0x0803u);
    z->t+=10; /* jp $055B */
    goto L_055B;
L_0806:
    CHK(0x0806u);
    z->t+=10; /* ld de,$0007 */
    {uint16_t v_=(uint16_t)(0x0007u); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_0809;
L_0809:
    CHK(0x0809u);
    z->t+=13; /* ld a,($08C2) */
    z->a=zt_z80_rd(z,0x08C2u);
    goto L_080C;
L_080C:
    CHK(0x080Cu);
    z->t+=4; /* ld b,a */
    z->b=(uint8_t)(z->a);
    goto L_080D;
L_080D:
    CHK(0x080Du);
    z->t+=7; /* ld h,$00 */
    z->h=(uint8_t)(0x00u);
    goto L_080F;
L_080F:
    CHK(0x080Fu);
    z->t+=14; /* ld ix,$1795 */
    z->ix=(uint16_t)(0x1795u);
    goto L_0813;
L_0813:
    CHK(0x0813u);
    z->t+=17; /* call $0828 */
    zt_z80_push(z,0x0816u); goto L_0828;
L_0816:
    CHK(0x0816u);
    z->t+=4; /* inc h */
    z->h=(uint8_t)(zt_z80_inc8(z,z->h));
    goto L_0817;
L_0817:
    CHK(0x0817u);
    z->t+=14; /* ld ix,$17C0 */
    z->ix=(uint16_t)(0x17C0u);
    goto L_081B;
L_081B:
    CHK(0x081Bu);
    z->t+=17; /* call $0828 */
    zt_z80_push(z,0x081Eu); goto L_0828;
L_081E:
    CHK(0x081Eu);
    z->t+=14; /* ld ix,$17D6 */
    z->ix=(uint16_t)(0x17D6u);
    goto L_0822;
L_0822:
    CHK(0x0822u);
    z->t+=17; /* call $0828 */
    zt_z80_push(z,0x0825u); goto L_0828;
L_0825:
    CHK(0x0825u);
    z->t+=10; /* ret */
    z->pc=zt_z80_pop(z); goto dispatch;
L_0826:
    CHK(0x0826u);
    z->t+=15; /* add ix,de */
    z->ix=(uint16_t)(zt_z80_add16(z,z->ix,DE));
    goto L_0828;
L_0828:
    CHK(0x0828u);
    z->t+=19; /* ld a,(ix+0) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(0))));
    goto L_082B;
L_082B:
    CHK(0x082Bu);
    z->t+=7; /* cp $FF */
    zt_z80_alu(z,7,0xFFu);
    goto L_082D;
L_082D:
    CHK(0x082Du);
    z->t+=11; /* ret z */
    if((z->f&ZF_Z)){ z->pc=zt_z80_pop(z); goto dispatch; } z->t-=6;
    goto L_082E;
L_082E:
    CHK(0x082Eu);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x0831u); goto L_02B7;
L_0831:
    CHK(0x0831u);
    z->t+=8; /* bit 3,a */
    zt_z80_bit(z,3,z->a);
    goto L_0833;
L_0833:
    CHK(0x0833u);
    z->t+=12; /* jr nz,$083B */
    if(!(z->f&ZF_Z)) goto L_083B;
    z->t-=5;
    goto L_0835;
L_0835:
    CHK(0x0835u);
    z->t+=8; /* bit 1,b */
    zt_z80_bit(z,1,z->b);
    goto L_0837;
L_0837:
    CHK(0x0837u);
    z->t+=12; /* jr z,$0826 */
    if((z->f&ZF_Z)) goto L_0826;
    z->t-=5;
    goto L_0839;
L_0839:
    CHK(0x0839u);
    z->t+=12; /* jr $083F */
    goto L_083F;
L_083B:
    CHK(0x083Bu);
    z->t+=8; /* bit 0,b */
    zt_z80_bit(z,0,z->b);
    goto L_083D;
L_083D:
    CHK(0x083Du);
    z->t+=12; /* jr z,$0826 */
    if((z->f&ZF_Z)) goto L_0826;
    z->t-=5;
    goto L_083F;
L_083F:
    CHK(0x083Fu);
    z->t+=8; /* bit 6,a */
    zt_z80_bit(z,6,z->a);
    goto L_0841;
L_0841:
    CHK(0x0841u);
    z->t+=12; /* jr z,$084F */
    if((z->f&ZF_Z)) goto L_084F;
    z->t-=5;
    goto L_0843;
L_0843:
    CHK(0x0843u);
    z->t+=23; /* dec (ix+6) */
    {uint16_t a_=(uint16_t)(z->ix+(6)); zt_z80_wr(z,a_,zt_z80_dec8(z,zt_z80_rd(z,a_)));}
    goto L_0846;
L_0846:
    CHK(0x0846u);
    z->t+=12; /* jr nz,$0826 */
    if(!(z->f&ZF_Z)) goto L_0826;
    z->t-=5;
    goto L_0848;
L_0848:
    CHK(0x0848u);
    z->t+=8; /* res 6,a */
    z->a=(uint8_t)(z->a&(uint8_t)~(1u<<6));
    goto L_084A;
L_084A:
    CHK(0x084Au);
    z->t+=19; /* ld (ix+0),a */
    zt_z80_wr(z,(uint16_t)(z->ix+(0)),z->a);
    goto L_084D;
L_084D:
    CHK(0x084Du);
    z->t+=12; /* jr $0826 */
    goto L_0826;
L_084F:
    CHK(0x084Fu);
    z->t+=8; /* bit 4,a */
    zt_z80_bit(z,4,z->a);
    goto L_0851;
L_0851:
    CHK(0x0851u);
    z->t+=12; /* jr z,$0826 */
    if((z->f&ZF_Z)) goto L_0826;
    z->t-=5;
    goto L_0853;
L_0853:
    CHK(0x0853u);
    z->t+=7; /* and $07 */
    zt_z80_alu(z,4,0x07u);
    goto L_0855;
L_0855:
    CHK(0x0855u);
    z->t+=4; /* ld c,a */
    z->c=(uint8_t)(z->a);
    goto L_0856;
L_0856:
    CHK(0x0856u);
    z->t+=23; /* inc (ix+4) */
    {uint16_t a_=(uint16_t)(z->ix+(4)); zt_z80_wr(z,a_,zt_z80_inc8(z,zt_z80_rd(z,a_)));}
    goto L_0859;
L_0859:
    CHK(0x0859u);
    z->t+=12; /* jr nz,$0826 */
    if(!(z->f&ZF_Z)) goto L_0826;
    z->t-=5;
    goto L_085B;
L_085B:
    CHK(0x085Bu);
    z->t+=23; /* inc (ix+5) */
    {uint16_t a_=(uint16_t)(z->ix+(5)); zt_z80_wr(z,a_,zt_z80_inc8(z,zt_z80_rd(z,a_)));}
    goto L_085E;
L_085E:
    CHK(0x085Eu);
    z->t+=12; /* jr nz,$0826 */
    if(!(z->f&ZF_Z)) goto L_0826;
    z->t-=5;
    goto L_0860;
L_0860:
    CHK(0x0860u);
    z->t+=23; /* res 4,(ix+0) */
    {uint16_t a_=(uint16_t)(z->ix+(0)); uint8_t r_=(uint8_t)(zt_z80_rd(z,a_)&(uint8_t)~(1u<<4)); zt_z80_wr(z,a_,r_); }
    goto L_0864;
L_0864:
    CHK(0x0864u);
    z->t+=23; /* res 3,(ix+0) */
    {uint16_t a_=(uint16_t)(z->ix+(0)); uint8_t r_=(uint8_t)(zt_z80_rd(z,a_)&(uint8_t)~(1u<<3)); zt_z80_wr(z,a_,r_); }
    goto L_0868;
L_0868:
    CHK(0x0868u);
    z->t+=19; /* ld a,(ix+0) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(0))));
    goto L_086B;
L_086B:
    CHK(0x086Bu);
    z->t+=7; /* and $2F */
    zt_z80_alu(z,4,0x2Fu);
    goto L_086D;
L_086D:
    CHK(0x086Du);
    z->t+=7; /* cp $26 */
    zt_z80_alu(z,7,0x26u);
    goto L_086F;
L_086F:
    CHK(0x086Fu);
    z->t+=12; /* jr z,$08A0 */
    if((z->f&ZF_Z)) goto L_08A0;
    z->t-=5;
    goto L_0871;
L_0871:
    CHK(0x0871u);
    z->t+=23; /* set 6,(ix+0) */
    {uint16_t a_=(uint16_t)(z->ix+(0)); uint8_t r_=(uint8_t)(zt_z80_rd(z,a_)|(1u<<6)); zt_z80_wr(z,a_,r_); }
    goto L_0875;
L_0875:
    CHK(0x0875u);
    z->t+=23; /* set 7,(ix+0) */
    {uint16_t a_=(uint16_t)(z->ix+(0)); uint8_t r_=(uint8_t)(zt_z80_rd(z,a_)|(1u<<7)); zt_z80_wr(z,a_,r_); }
    goto L_0879;
L_0879:
    CHK(0x0879u);
    z->t+=8; /* bit 0,h */
    zt_z80_bit(z,0,z->h);
    goto L_087B;
L_087B:
    CHK(0x087Bu);
    z->t+=12; /* jr z,$088C */
    if((z->f&ZF_Z)) goto L_088C;
    z->t-=5;
    goto L_087D;
L_087D:
    CHK(0x087Du);
    z->t+=4; /* ld e,c */
    z->e=(uint8_t)(z->c);
    goto L_087E;
L_087E:
    CHK(0x087Eu);
    z->t+=14; /* ld iy,$0009 */
    z->iy=(uint16_t)(0x0009u);
    goto L_0882;
L_0882:
    CHK(0x0882u);
    z->t+=15; /* add iy,de */
    z->iy=(uint16_t)(zt_z80_add16(z,z->iy,DE));
    goto L_0884;
L_0884:
    CHK(0x0884u);
    z->t+=7; /* ld e,$07 */
    z->e=(uint8_t)(0x07u);
    goto L_0886;
L_0886:
    CHK(0x0886u);
    z->t+=23; /* set 1,(iy+0) */
    {uint16_t a_=(uint16_t)(z->iy+(0)); uint8_t r_=(uint8_t)(zt_z80_rd(z,a_)|(1u<<1)); zt_z80_wr(z,a_,r_); }
    goto L_088A;
L_088A:
    CHK(0x088Au);
    z->t+=12; /* jr $0826 */
    goto L_0826;
L_088C:
    CHK(0x088Cu);
    z->t+=14; /* ld iy,$4000 */
    z->iy=(uint16_t)(0x4000u);
    goto L_0890;
L_0890:
    CHK(0x0890u);
    z->t+=4; /* ld a,c */
    z->a=(uint8_t)(z->c);
    goto L_0891;
L_0891:
    CHK(0x0891u);
    z->t+=20; /* bit 7,(iy+0) */
    zt_z80_bit(z,7,zt_z80_rd(z,(uint16_t)(z->iy+(0))));
    goto L_0895;
L_0895:
    CHK(0x0895u);
    z->t+=12; /* jr nz,$0891 */
    if(!(z->f&ZF_Z)) goto L_0891;
    z->t-=5;
    goto L_0897;
L_0897:
    CHK(0x0897u);
    z->t+=19; /* ld (iy+0),$28 */
    zt_z80_wr(z,(uint16_t)(z->iy+(0)),0x28u);
    goto L_089B;
L_089B:
    CHK(0x089Bu);
    z->t+=19; /* ld (iy+1),a */
    zt_z80_wr(z,(uint16_t)(z->iy+(1)),z->a);
    goto L_089E;
L_089E:
    CHK(0x089Eu);
    z->t+=12; /* jr $0826 */
    goto L_0826;
L_08A0:
    CHK(0x08A0u);
    z->t+=17; /* call $1714 */
    zt_z80_push(z,0x08A3u); goto L_1714;
L_08A3:
    CHK(0x08A3u);
    z->t+=12; /* jr $0826 */
    goto L_0826;
L_08A5:
    CHK(0x08A5u);
    z->t+=17; /* call $01D1 */
    zt_z80_push(z,0x08A8u); goto L_01D1;
L_08A8:
    CHK(0x08A8u);
    z->t+=7; /* ld d,$00 */
    z->d=(uint8_t)(0x00u);
    goto L_08AA;
L_08AA:
    CHK(0x08AAu);
    z->t+=4; /* ld e,a */
    z->e=(uint8_t)(z->a);
    goto L_08AB;
L_08AB:
    CHK(0x08ABu);
    z->t+=8; /* sla e */
    z->e=(uint8_t)(zt_z80_rot(z,4,z->e));
    goto L_08AD;
L_08AD:
    CHK(0x08ADu);
    z->t+=8; /* sla e */
    z->e=(uint8_t)(zt_z80_rot(z,4,z->e));
    goto L_08AF;
L_08AF:
    CHK(0x08AFu);
    z->t+=8; /* sla e */
    z->e=(uint8_t)(zt_z80_rot(z,4,z->e));
    goto L_08B1;
L_08B1:
    CHK(0x08B1u);
    z->t+=8; /* sla e */
    z->e=(uint8_t)(zt_z80_rot(z,4,z->e));
    goto L_08B3;
L_08B3:
    CHK(0x08B3u);
    z->t+=8; /* sla e */
    z->e=(uint8_t)(zt_z80_rot(z,4,z->e));
    goto L_08B5;
L_08B5:
    CHK(0x08B5u);
    z->t+=8; /* rl d */
    z->d=(uint8_t)(zt_z80_rot(z,2,z->d));
    goto L_08B7;
L_08B7:
    CHK(0x08B7u);
    z->t+=14; /* ld ix,$1B80 */
    z->ix=(uint16_t)(0x1B80u);
    goto L_08BB;
L_08BB:
    CHK(0x08BBu);
    z->t+=15; /* add ix,de */
    z->ix=(uint16_t)(zt_z80_add16(z,z->ix,DE));
    goto L_08BD;
L_08BD:
    CHK(0x08BDu);
    z->t+=10; /* ret */
    z->pc=zt_z80_pop(z); goto dispatch;
L_08C3:
    CHK(0x08C3u);
    z->t+=4; /* exx */
    {uint8_t t_=z->b;z->b=z->b_;z->b_=t_;}
    {uint8_t t_=z->c;z->c=z->c_;z->c_=t_;}
    {uint8_t t_=z->d;z->d=z->d_;z->d_=t_;}
    {uint8_t t_=z->e;z->e=z->e_;z->e_=t_;}
    {uint8_t t_=z->h;z->h=z->h_;z->h_=t_;}
    {uint8_t t_=z->l;z->l=z->l_;z->l_=t_;}
    goto L_08C4;
L_08C4:
    CHK(0x08C4u);
    z->t+=7; /* ld b,$15 */
    z->b=(uint8_t)(0x15u);
    goto L_08C6;
L_08C6:
    CHK(0x08C6u);
    z->t+=7; /* ld d,$1F */
    z->d=(uint8_t)(0x1Fu);
    goto L_08C8;
L_08C8:
    CHK(0x08C8u);
    z->t+=10; /* ld hl,$4000 */
    {uint16_t v_=(uint16_t)(0x4000u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_08CB;
L_08CB:
    CHK(0x08CBu);
    z->t+=4; /* exx */
    {uint8_t t_=z->b;z->b=z->b_;z->b_=t_;}
    {uint8_t t_=z->c;z->c=z->c_;z->c_=t_;}
    {uint8_t t_=z->d;z->d=z->d_;z->d_=t_;}
    {uint8_t t_=z->e;z->e=z->e_;z->e_=t_;}
    {uint8_t t_=z->h;z->h=z->h_;z->h_=t_;}
    {uint8_t t_=z->l;z->l=z->l_;z->l_=t_;}
    goto L_08CC;
L_08CC:
    CHK(0x08CCu);
    z->t+=4; /* ei */
    z->iff1=z->iff2=1; z->ei_delay=1;
    goto L_08CD;
L_08CD:
    CHK(0x08CDu);
    z->t+=10; /* ld hl,$7F11 */
    {uint16_t v_=(uint16_t)(0x7F11u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_08D0;
L_08D0:
    CHK(0x08D0u);
    z->t+=10; /* ld (hl),$9F */
    zt_z80_wr(z,HL,(uint8_t)(0x9Fu));
    goto L_08D2;
L_08D2:
    CHK(0x08D2u);
    z->t+=10; /* ld (hl),$BF */
    zt_z80_wr(z,HL,(uint8_t)(0xBFu));
    goto L_08D4;
L_08D4:
    CHK(0x08D4u);
    z->t+=10; /* ld (hl),$DF */
    zt_z80_wr(z,HL,(uint8_t)(0xDFu));
    goto L_08D6;
L_08D6:
    CHK(0x08D6u);
    z->t+=10; /* ld (hl),$FF */
    zt_z80_wr(z,HL,(uint8_t)(0xFFu));
    goto L_08D8;
L_08D8:
    CHK(0x08D8u);
    z->t+=10; /* ld hl,$188A */
    {uint16_t v_=(uint16_t)(0x188Au); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_08DB;
L_08DB:
    CHK(0x08DBu);
    z->t+=10; /* ld de,$0027 */
    {uint16_t v_=(uint16_t)(0x0027u); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_08DE;
L_08DE:
    CHK(0x08DEu);
    z->t+=7; /* ld b,$10 */
    z->b=(uint8_t)(0x10u);
    goto L_08E0;
L_08E0:
    CHK(0x08E0u);
    z->t+=10; /* ld (hl),$FF */
    zt_z80_wr(z,HL,(uint8_t)(0xFFu));
    goto L_08E2;
L_08E2:
    CHK(0x08E2u);
    z->t+=11; /* add hl,de */
    {uint16_t v_=(uint16_t)(zt_z80_add16(z,HL,DE)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_08E3;
L_08E3:
    CHK(0x08E3u);
    z->t+=4; /* dec b */
    z->b=(uint8_t)(zt_z80_dec8(z,z->b));
    goto L_08E4;
L_08E4:
    CHK(0x08E4u);
    z->t+=12; /* jr nz,$08E0 */
    if(!(z->f&ZF_Z)) goto L_08E0;
    z->t-=5;
    goto L_08E6;
L_08E6:
    CHK(0x08E6u);
    z->t+=16; /* ld hl,($02B7) */
    {uint16_t v_=(uint16_t)(zt_z80_rd16(z,0x02B7u)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_08E9;
L_08E9:
    CHK(0x08E9u);
    z->t+=16; /* ld ($02B3),hl */
    zt_z80_wr16(z,0x02B3u,HL);
    goto L_08EC;
L_08EC:
    CHK(0x08ECu);
    z->t+=16; /* ld hl,($02C4) */
    {uint16_t v_=(uint16_t)(zt_z80_rd16(z,0x02C4u)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_08EF;
L_08EF:
    CHK(0x08EFu);
    z->t+=16; /* ld ($02B5),hl */
    zt_z80_wr16(z,0x02B5u,HL);
    goto L_08F2;
L_08F2:
    CHK(0x08F2u);
    z->t+=7; /* ld a,$C9 */
    z->a=(uint8_t)(0xC9u);
    goto L_08F4;
L_08F4:
    CHK(0x08F4u);
    z->t+=13; /* ld ($02B7),a */
    zt_z80_wr(z,0x02B7u,z->a);
    goto L_08F7;
L_08F7:
    CHK(0x08F7u);
    z->t+=17; /* call $0041 */
    zt_z80_push(z,0x08FAu); goto L_0041;
L_08FA:
    CHK(0x08FAu);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x08FDu); goto L_02B7;
L_08FD:
    CHK(0x08FDu);
    z->t+=17; /* call $0302 */
    zt_z80_push(z,0x0900u); goto L_0302;
L_0900:
    CHK(0x0900u);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x0903u); goto L_02B7;
L_0903:
    CHK(0x0903u);
    z->t+=17; /* call $0041 */
    zt_z80_push(z,0x0906u); goto L_0041;
L_0906:
    CHK(0x0906u);
    z->t+=7; /* ld b,$00 */
    z->b=(uint8_t)(0x00u);
    goto L_0908;
L_0908:
    CHK(0x0908u);
    z->t+=13; /* ld a,($0040) */
    z->a=zt_z80_rd(z,0x0040u);
    goto L_090B;
L_090B:
    CHK(0x090Bu);
    z->t+=7; /* sub $01 */
    zt_z80_alu(z,2,0x01u);
    goto L_090D;
L_090D:
    CHK(0x090Du);
    z->t+=12; /* jr c,$091A */
    if((z->f&ZF_C)) goto L_091A;
    z->t-=5;
    goto L_090F;
L_090F:
    CHK(0x090Fu);
    z->t+=13; /* ld ($0040),a */
    zt_z80_wr(z,0x0040u,z->a);
    goto L_0912;
L_0912:
    CHK(0x0912u);
    z->t+=17; /* call $0066 */
    zt_z80_push(z,0x0915u); goto L_0066;
L_0915:
    CHK(0x0915u);
    z->t+=17; /* call $0041 */
    zt_z80_push(z,0x0918u); goto L_0041;
L_0918:
    CHK(0x0918u);
    z->t+=7; /* ld b,$01 */
    z->b=(uint8_t)(0x01u);
    goto L_091A;
L_091A:
    CHK(0x091Au);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x091Du); goto L_02B7;
L_091D:
    CHK(0x091Du);
    z->t+=13; /* ld a,($08C1) */
    z->a=zt_z80_rd(z,0x08C1u);
    goto L_0920;
L_0920:
    CHK(0x0920u);
    z->t+=7; /* sub $01 */
    zt_z80_alu(z,2,0x01u);
    goto L_0922;
L_0922:
    CHK(0x0922u);
    z->t+=12; /* jr c,$0929 */
    if((z->f&ZF_C)) goto L_0929;
    z->t-=5;
    goto L_0924;
L_0924:
    CHK(0x0924u);
    z->t+=13; /* ld ($08C1),a */
    zt_z80_wr(z,0x08C1u,z->a);
    goto L_0927;
L_0927:
    CHK(0x0927u);
    z->t+=8; /* set 1,b */
    z->b=(uint8_t)(z->b|(1u<<1));
    goto L_0929;
L_0929:
    CHK(0x0929u);
    z->t+=4; /* ld a,b */
    z->a=(uint8_t)(z->b);
    goto L_092A;
L_092A:
    CHK(0x092Au);
    z->t+=4; /* or a */
    zt_z80_alu(z,6,z->a);
    goto L_092B;
L_092B:
    CHK(0x092Bu);
    z->t+=12; /* jr z,$0942 */
    if((z->f&ZF_Z)) goto L_0942;
    z->t-=5;
    goto L_092D;
L_092D:
    CHK(0x092Du);
    z->t+=13; /* ld ($08C2),a */
    zt_z80_wr(z,0x08C2u,z->a);
    goto L_0930;
L_0930:
    CHK(0x0930u);
    z->t+=17; /* call $0ECA */
    zt_z80_push(z,0x0933u); goto L_0ECA;
L_0933:
    CHK(0x0933u);
    z->t+=17; /* call $0041 */
    zt_z80_push(z,0x0936u); goto L_0041;
L_0936:
    CHK(0x0936u);
    z->t+=17; /* call $0806 */
    zt_z80_push(z,0x0939u); goto L_0806;
L_0939:
    CHK(0x0939u);
    z->t+=17; /* call $0041 */
    zt_z80_push(z,0x093Cu); goto L_0041;
L_093C:
    CHK(0x093Cu);
    z->t+=17; /* call $0458 */
    zt_z80_push(z,0x093Fu); goto L_0458;
L_093F:
    CHK(0x093Fu);
    z->t+=17; /* call $0041 */
    zt_z80_push(z,0x0942u); goto L_0041;
L_0942:
    CHK(0x0942u);
    z->t+=17; /* call $0FC8 */
    zt_z80_push(z,0x0945u); goto L_0FC8;
L_0945:
    CHK(0x0945u);
    z->t+=13; /* ld a,($0036) */
    z->a=zt_z80_rd(z,0x0036u);
    goto L_0948;
L_0948:
    CHK(0x0948u);
    z->t+=4; /* ld b,a */
    z->b=(uint8_t)(z->a);
    goto L_0949;
L_0949:
    CHK(0x0949u);
    z->t+=13; /* ld a,($0037) */
    z->a=zt_z80_rd(z,0x0037u);
    goto L_094C;
L_094C:
    CHK(0x094Cu);
    z->t+=4; /* cp b */
    zt_z80_alu(z,7,z->b);
    goto L_094D;
L_094D:
    CHK(0x094Du);
    z->t+=10; /* jp z,$08F7 */
    if((z->f&ZF_Z)) goto L_08F7;
    goto L_0950;
L_0950:
    CHK(0x0950u);
    z->t+=17; /* call $01D1 */
    zt_z80_push(z,0x0953u); goto L_01D1;
L_0953:
    CHK(0x0953u);
    z->t+=7; /* cp $FF */
    zt_z80_alu(z,7,0xFFu);
    goto L_0955;
L_0955:
    CHK(0x0955u);
    z->t+=10; /* jp nz,$08F7 */
    if(!(z->f&ZF_Z)) goto L_08F7;
    goto L_0958;
L_0958:
    CHK(0x0958u);
    z->t+=17; /* call $01D1 */
    zt_z80_push(z,0x095Bu); goto L_01D1;
L_095B:
    CHK(0x095Bu);
    z->t+=7; /* cp $00 */
    zt_z80_alu(z,7,0x00u);
    goto L_095D;
L_095D:
    CHK(0x095Du);
    z->t+=10; /* jp z,$09D6 */
    if((z->f&ZF_Z)) goto L_09D6;
    goto L_0960;
L_0960:
    CHK(0x0960u);
    z->t+=7; /* cp $01 */
    zt_z80_alu(z,7,0x01u);
    goto L_0962;
L_0962:
    CHK(0x0962u);
    z->t+=10; /* jp z,$09EA */
    if((z->f&ZF_Z)) goto L_09EA;
    goto L_0965;
L_0965:
    CHK(0x0965u);
    z->t+=7; /* cp $02 */
    zt_z80_alu(z,7,0x02u);
    goto L_0967;
L_0967:
    CHK(0x0967u);
    z->t+=10; /* jp z,$09F8 */
    if((z->f&ZF_Z)) goto L_09F8;
    goto L_096A;
L_096A:
    CHK(0x096Au);
    z->t+=7; /* cp $03 */
    zt_z80_alu(z,7,0x03u);
    goto L_096C;
L_096C:
    CHK(0x096Cu);
    z->t+=10; /* jp z,$09FE */
    if((z->f&ZF_Z)) goto L_09FE;
    goto L_096F;
L_096F:
    CHK(0x096Fu);
    z->t+=7; /* cp $04 */
    zt_z80_alu(z,7,0x04u);
    goto L_0971;
L_0971:
    CHK(0x0971u);
    z->t+=10; /* jp z,$0A07 */
    if((z->f&ZF_Z)) goto L_0A07;
    goto L_0974;
L_0974:
    CHK(0x0974u);
    z->t+=7; /* cp $05 */
    zt_z80_alu(z,7,0x05u);
    goto L_0976;
L_0976:
    CHK(0x0976u);
    z->t+=10; /* jp z,$0A4B */
    if((z->f&ZF_Z)) goto L_0A4B;
    goto L_0979;
L_0979:
    CHK(0x0979u);
    z->t+=7; /* cp $06 */
    zt_z80_alu(z,7,0x06u);
    goto L_097B;
L_097B:
    CHK(0x097Bu);
    z->t+=10; /* jp z,$0A54 */
    if((z->f&ZF_Z)) goto L_0A54;
    goto L_097E;
L_097E:
    CHK(0x097Eu);
    z->t+=7; /* cp $07 */
    zt_z80_alu(z,7,0x07u);
    goto L_0980;
L_0980:
    CHK(0x0980u);
    z->t+=10; /* jp z,$0A6D */
    if((z->f&ZF_Z)) goto L_0A6D;
    goto L_0983;
L_0983:
    CHK(0x0983u);
    z->t+=7; /* cp $0B */
    zt_z80_alu(z,7,0x0Bu);
    goto L_0985;
L_0985:
    CHK(0x0985u);
    z->t+=10; /* jp z,$0A96 */
    if((z->f&ZF_Z)) goto L_0A96;
    goto L_0988;
L_0988:
    CHK(0x0988u);
    z->t+=7; /* cp $0C */
    zt_z80_alu(z,7,0x0Cu);
    goto L_098A;
L_098A:
    CHK(0x098Au);
    z->t+=10; /* jp z,$0AB1 */
    if((z->f&ZF_Z)) goto L_0AB1;
    goto L_098D;
L_098D:
    CHK(0x098Du);
    z->t+=7; /* cp $0D */
    zt_z80_alu(z,7,0x0Du);
    goto L_098F;
L_098F:
    CHK(0x098Fu);
    z->t+=10; /* jp z,$0AC9 */
    if((z->f&ZF_Z)) goto L_0AC9;
    goto L_0992;
L_0992:
    CHK(0x0992u);
    z->t+=7; /* cp $0E */
    zt_z80_alu(z,7,0x0Eu);
    goto L_0994;
L_0994:
    CHK(0x0994u);
    z->t+=10; /* jp z,$0ACF */
    if((z->f&ZF_Z)) goto L_0ACF;
    goto L_0997;
L_0997:
    CHK(0x0997u);
    z->t+=7; /* cp $10 */
    zt_z80_alu(z,7,0x10u);
    goto L_0999;
L_0999:
    CHK(0x0999u);
    z->t+=10; /* jp z,$0A84 */
    if((z->f&ZF_Z)) goto L_0A84;
    goto L_099C;
L_099C:
    CHK(0x099Cu);
    z->t+=7; /* cp $12 */
    zt_z80_alu(z,7,0x12u);
    goto L_099E;
L_099E:
    CHK(0x099Eu);
    z->t+=10; /* jp z,$0A8D */
    if((z->f&ZF_Z)) goto L_0A8D;
    goto L_09A1;
L_09A1:
    CHK(0x09A1u);
    z->t+=7; /* cp $14 */
    zt_z80_alu(z,7,0x14u);
    goto L_09A3;
L_09A3:
    CHK(0x09A3u);
    z->t+=10; /* jp z,$0AE6 */
    if((z->f&ZF_Z)) goto L_0AE6;
    goto L_09A6;
L_09A6:
    CHK(0x09A6u);
    z->t+=7; /* cp $16 */
    zt_z80_alu(z,7,0x16u);
    goto L_09A8;
L_09A8:
    CHK(0x09A8u);
    z->t+=10; /* jp z,$0AF2 */
    if((z->f&ZF_Z)) goto L_0AF2;
    goto L_09AB;
L_09AB:
    CHK(0x09ABu);
    z->t+=7; /* cp $17 */
    zt_z80_alu(z,7,0x17u);
    goto L_09AD;
L_09AD:
    CHK(0x09ADu);
    z->t+=10; /* jp z,$0B12 */
    if((z->f&ZF_Z)) goto L_0B12;
    goto L_09B0;
L_09B0:
    CHK(0x09B0u);
    z->t+=7; /* cp $1A */
    zt_z80_alu(z,7,0x1Au);
    goto L_09B2;
L_09B2:
    CHK(0x09B2u);
    z->t+=10; /* jp z,$0B4F */
    if((z->f&ZF_Z)) goto L_0B4F;
    goto L_09B5;
L_09B5:
    CHK(0x09B5u);
    z->t+=7; /* cp $1B */
    zt_z80_alu(z,7,0x1Bu);
    goto L_09B7;
L_09B7:
    CHK(0x09B7u);
    z->t+=10; /* jp z,$0B64 */
    if((z->f&ZF_Z)) goto L_0B64;
    goto L_09BA;
L_09BA:
    CHK(0x09BAu);
    z->t+=7; /* cp $1C */
    zt_z80_alu(z,7,0x1Cu);
    goto L_09BC;
L_09BC:
    CHK(0x09BCu);
    z->t+=10; /* jp z,$0B75 */
    if((z->f&ZF_Z)) goto L_0B75;
    goto L_09BF;
L_09BF:
    CHK(0x09BFu);
    z->t+=7; /* cp $1D */
    zt_z80_alu(z,7,0x1Du);
    goto L_09C1;
L_09C1:
    CHK(0x09C1u);
    z->t+=10; /* jp z,$0B7F */
    if((z->f&ZF_Z)) goto L_0B7F;
    goto L_09C4;
L_09C4:
    CHK(0x09C4u);
    z->t+=7; /* cp $1E */
    zt_z80_alu(z,7,0x1Eu);
    goto L_09C6;
L_09C6:
    CHK(0x09C6u);
    z->t+=10; /* jp z,$0A10 */
    if((z->f&ZF_Z)) goto L_0A10;
    goto L_09C9;
L_09C9:
    CHK(0x09C9u);
    z->t+=7; /* cp $1F */
    zt_z80_alu(z,7,0x1Fu);
    goto L_09CB;
L_09CB:
    CHK(0x09CBu);
    z->t+=10; /* jp z,$0BA8 */
    if((z->f&ZF_Z)) goto L_0BA8;
    goto L_09CE;
L_09CE:
    CHK(0x09CEu);
    z->t+=7; /* cp $20 */
    zt_z80_alu(z,7,0x20u);
    goto L_09D0;
L_09D0:
    CHK(0x09D0u);
    z->t+=10; /* jp z,$0BB4 */
    if((z->f&ZF_Z)) goto L_0BB4;
    goto L_09D3;
L_09D3:
    CHK(0x09D3u);
    z->t+=10; /* jp $08F7 */
    goto L_08F7;
L_09D6:
    CHK(0x09D6u);
    z->t+=17; /* call $08A5 */
    zt_z80_push(z,0x09D9u); goto L_08A5;
L_09D9:
    CHK(0x09D9u);
    z->t+=4; /* ld b,a */
    z->b=(uint8_t)(z->a);
    goto L_09DA;
L_09DA:
    CHK(0x09DAu);
    z->t+=17; /* call $1153 */
    zt_z80_push(z,0x09DDu); goto L_1153;
L_09DD:
    CHK(0x09DDu);
    z->t+=16; /* ld ($0456),hl */
    zt_z80_wr16(z,0x0456u,HL);
    goto L_09E0;
L_09E0:
    CHK(0x09E0u);
    z->t+=17; /* call $01D1 */
    zt_z80_push(z,0x09E3u); goto L_01D1;
L_09E3:
    CHK(0x09E3u);
    z->t+=4; /* ld c,a */
    z->c=(uint8_t)(z->a);
    goto L_09E4;
L_09E4:
    CHK(0x09E4u);
    z->t+=17; /* call $1208 */
    zt_z80_push(z,0x09E7u); goto L_1208;
L_09E7:
    CHK(0x09E7u);
    z->t+=10; /* jp $08F7 */
    goto L_08F7;
L_09EA:
    CHK(0x09EAu);
    z->t+=17; /* call $01D1 */
    zt_z80_push(z,0x09EDu); goto L_01D1;
L_09ED:
    CHK(0x09EDu);
    z->t+=4; /* ld b,a */
    z->b=(uint8_t)(z->a);
    goto L_09EE;
L_09EE:
    CHK(0x09EEu);
    z->t+=17; /* call $01D1 */
    zt_z80_push(z,0x09F1u); goto L_01D1;
L_09F1:
    CHK(0x09F1u);
    z->t+=4; /* ld c,a */
    z->c=(uint8_t)(z->a);
    goto L_09F2;
L_09F2:
    CHK(0x09F2u);
    z->t+=17; /* call $16A0 */
    zt_z80_push(z,0x09F5u); goto L_16A0;
L_09F5:
    CHK(0x09F5u);
    z->t+=10; /* jp $08F7 */
    goto L_08F7;
L_09F8:
    CHK(0x09F8u);
    z->t+=17; /* call $172A */
    zt_z80_push(z,0x09FBu); goto L_172A;
L_09FB:
    CHK(0x09FBu);
    z->t+=10; /* jp $08F7 */
    goto L_08F7;
L_09FE:
    CHK(0x09FEu);
    z->t+=17; /* call $01D1 */
    zt_z80_push(z,0x0A01u); goto L_01D1;
L_0A01:
    CHK(0x0A01u);
    z->t+=17; /* call $176A */
    zt_z80_push(z,0x0A04u); goto L_176A;
L_0A04:
    CHK(0x0A04u);
    z->t+=10; /* jp $08F7 */
    goto L_08F7;
L_0A07:
    CHK(0x0A07u);
    z->t+=17; /* call $01D1 */
    zt_z80_push(z,0x0A0Au); goto L_01D1;
L_0A0A:
    CHK(0x0A0Au);
    z->t+=17; /* call $0F58 */
    zt_z80_push(z,0x0A0Du); goto L_0F58;
L_0A0D:
    CHK(0x0A0Du);
    z->t+=10; /* jp $08F7 */
    goto L_08F7;
L_0A10:
    CHK(0x0A10u);
    z->t+=17; /* call $01D1 */
    zt_z80_push(z,0x0A13u); goto L_01D1;
L_0A13:
    CHK(0x0A13u);
    z->t+=4; /* ld c,a */
    z->c=(uint8_t)(z->a);
    goto L_0A14;
L_0A14:
    CHK(0x0A14u);
    z->t+=17; /* call $01D1 */
    zt_z80_push(z,0x0A17u); goto L_01D1;
L_0A17:
    CHK(0x0A17u);
    z->t+=4; /* ld h,a */
    z->h=(uint8_t)(z->a);
    goto L_0A18;
L_0A18:
    CHK(0x0A18u);
    z->t+=7; /* ld l,$00 */
    z->l=(uint8_t)(0x00u);
    goto L_0A1A;
L_0A1A:
    CHK(0x0A1Au);
    z->t+=14; /* ld ix,$1B80 */
    z->ix=(uint16_t)(0x1B80u);
    goto L_0A1E;
L_0A1E:
    CHK(0x0A1Eu);
    z->t+=10; /* ld de,$0020 */
    {uint16_t v_=(uint16_t)(0x0020u); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_0A21;
L_0A21:
    CHK(0x0A21u);
    z->t+=7; /* ld b,$10 */
    z->b=(uint8_t)(0x10u);
    goto L_0A23;
L_0A23:
    CHK(0x0A23u);
    z->t+=20; /* bit 0,(ix+6) */
    zt_z80_bit(z,0,zt_z80_rd(z,(uint16_t)(z->ix+(6))));
    goto L_0A27;
L_0A27:
    CHK(0x0A27u);
    z->t+=12; /* jr z,$0A3C */
    if((z->f&ZF_Z)) goto L_0A3C;
    z->t-=5;
    goto L_0A29;
L_0A29:
    CHK(0x0A29u);
    z->t+=19; /* ld a,(ix+14) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(14))));
    goto L_0A2C;
L_0A2C:
    CHK(0x0A2Cu);
    z->t+=4; /* cp c */
    zt_z80_alu(z,7,z->c);
    goto L_0A2D;
L_0A2D:
    CHK(0x0A2Du);
    z->t+=12; /* jr nz,$0A3C */
    if(!(z->f&ZF_Z)) goto L_0A3C;
    z->t-=5;
    goto L_0A2F;
L_0A2F:
    CHK(0x0A2Fu);
    z->t+=19; /* ld a,(ix+15) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(15))));
    goto L_0A32;
L_0A32:
    CHK(0x0A32u);
    z->t+=4; /* cp h */
    zt_z80_alu(z,7,z->h);
    goto L_0A33;
L_0A33:
    CHK(0x0A33u);
    z->t+=12; /* jr nz,$0A3C */
    if(!(z->f&ZF_Z)) goto L_0A3C;
    z->t-=5;
    goto L_0A35;
L_0A35:
    CHK(0x0A35u);
    z->t+=4; /* ld a,l */
    z->a=(uint8_t)(z->l);
    goto L_0A36;
L_0A36:
    CHK(0x0A36u);
    z->t+=17; /* call $0F58 */
    zt_z80_push(z,0x0A39u); goto L_0F58;
L_0A39:
    CHK(0x0A39u);
    z->t+=10; /* jp $08F7 */
    goto L_08F7;
L_0A3C:
    CHK(0x0A3Cu);
    z->t+=15; /* add ix,de */
    z->ix=(uint16_t)(zt_z80_add16(z,z->ix,DE));
    goto L_0A3E;
L_0A3E:
    CHK(0x0A3Eu);
    z->t+=4; /* inc l */
    z->l=(uint8_t)(zt_z80_inc8(z,z->l));
    goto L_0A3F;
L_0A3F:
    CHK(0x0A3Fu);
    z->t+=4; /* dec b */
    z->b=(uint8_t)(zt_z80_dec8(z,z->b));
    goto L_0A40;
L_0A40:
    CHK(0x0A40u);
    z->t+=12; /* jr nz,$0A23 */
    if(!(z->f&ZF_Z)) goto L_0A23;
    z->t-=5;
    goto L_0A42;
L_0A42:
    CHK(0x0A42u);
    z->t+=17; /* call $01D1 */
    zt_z80_push(z,0x0A45u); goto L_01D1;
L_0A45:
    CHK(0x0A45u);
    z->t+=17; /* call $01D1 */
    zt_z80_push(z,0x0A48u); goto L_01D1;
L_0A48:
    CHK(0x0A48u);
    z->t+=10; /* jp $08F7 */
    goto L_08F7;
L_0A4B:
    CHK(0x0A4Bu);
    z->t+=17; /* call $01D1 */
    zt_z80_push(z,0x0A4Eu); goto L_01D1;
L_0A4E:
    CHK(0x0A4Eu);
    z->t+=17; /* call $0E1D */
    zt_z80_push(z,0x0A51u); goto L_0E1D;
L_0A51:
    CHK(0x0A51u);
    z->t+=10; /* jp $08F7 */
    goto L_08F7;
L_0A54:
    CHK(0x0A54u);
    z->t+=17; /* call $08A5 */
    zt_z80_push(z,0x0A57u); goto L_08A5;
L_0A57:
    CHK(0x0A57u);
    z->t+=4; /* ld b,a */
    z->b=(uint8_t)(z->a);
    goto L_0A58;
L_0A58:
    CHK(0x0A58u);
    z->t+=17; /* call $01D1 */
    zt_z80_push(z,0x0A5Bu); goto L_01D1;
L_0A5B:
    CHK(0x0A5Bu);
    z->t+=19; /* ld (ix+29),a */
    zt_z80_wr(z,(uint16_t)(z->ix+(29)),z->a);
    goto L_0A5E;
L_0A5E:
    CHK(0x0A5Eu);
    z->t+=20; /* bit 6,(ix+6) */
    zt_z80_bit(z,6,zt_z80_rd(z,(uint16_t)(z->ix+(6))));
    goto L_0A62;
L_0A62:
    CHK(0x0A62u);
    z->t+=10; /* jp nz,$08F7 */
    if(!(z->f&ZF_Z)) goto L_08F7;
    goto L_0A65;
L_0A65:
    CHK(0x0A65u);
    z->t+=4; /* ld c,a */
    z->c=(uint8_t)(z->a);
    goto L_0A66;
L_0A66:
    CHK(0x0A66u);
    z->t+=4; /* ld e,b */
    z->e=(uint8_t)(z->b);
    goto L_0A67;
L_0A67:
    CHK(0x0A67u);
    z->t+=17; /* call $0E2F */
    zt_z80_push(z,0x0A6Au); goto L_0E2F;
L_0A6A:
    CHK(0x0A6Au);
    z->t+=10; /* jp $08F7 */
    goto L_08F7;
L_0A6D:
    CHK(0x0A6Du);
    z->t+=17; /* call $08A5 */
    zt_z80_push(z,0x0A70u); goto L_08A5;
L_0A70:
    CHK(0x0A70u);
    z->t+=17; /* call $01D1 */
    zt_z80_push(z,0x0A73u); goto L_01D1;
L_0A73:
    CHK(0x0A73u);
    z->t+=4; /* or a */
    zt_z80_alu(z,6,z->a);
    goto L_0A74;
L_0A74:
    CHK(0x0A74u);
    z->t+=12; /* jr z,$0A7D */
    if((z->f&ZF_Z)) goto L_0A7D;
    z->t-=5;
    goto L_0A76;
L_0A76:
    CHK(0x0A76u);
    z->t+=23; /* set 6,(ix+6) */
    {uint16_t a_=(uint16_t)(z->ix+(6)); uint8_t r_=(uint8_t)(zt_z80_rd(z,a_)|(1u<<6)); zt_z80_wr(z,a_,r_); }
    goto L_0A7A;
L_0A7A:
    CHK(0x0A7Au);
    z->t+=10; /* jp $08F7 */
    goto L_08F7;
L_0A7D:
    CHK(0x0A7Du);
    z->t+=23; /* res 6,(ix+6) */
    {uint16_t a_=(uint16_t)(z->ix+(6)); uint8_t r_=(uint8_t)(zt_z80_rd(z,a_)&(uint8_t)~(1u<<6)); zt_z80_wr(z,a_,r_); }
    goto L_0A81;
L_0A81:
    CHK(0x0A81u);
    z->t+=10; /* jp $08F7 */
    goto L_08F7;
L_0A84:
    CHK(0x0A84u);
    z->t+=17; /* call $01D1 */
    zt_z80_push(z,0x0A87u); goto L_01D1;
L_0A87:
    CHK(0x0A87u);
    z->t+=17; /* call $0BDF */
    zt_z80_push(z,0x0A8Au); goto L_0BDF;
L_0A8A:
    CHK(0x0A8Au);
    z->t+=10; /* jp $08F7 */
    goto L_08F7;
L_0A8D:
    CHK(0x0A8Du);
    z->t+=17; /* call $01D1 */
    zt_z80_push(z,0x0A90u); goto L_01D1;
L_0A90:
    CHK(0x0A90u);
    z->t+=17; /* call $0CA0 */
    zt_z80_push(z,0x0A93u); goto L_0CA0;
L_0A93:
    CHK(0x0A93u);
    z->t+=10; /* jp $08F7 */
    goto L_08F7;
L_0A96:
    CHK(0x0A96u);
    z->t+=10; /* ld hl,$0AA5 */
    {uint16_t v_=(uint16_t)(0x0AA5u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0A99;
L_0A99:
    CHK(0x0A99u);
    z->t+=7; /* ld b,$0C */
    z->b=(uint8_t)(0x0Cu);
    goto L_0A9B;
L_0A9B:
    CHK(0x0A9Bu);
    z->t+=17; /* call $01D1 */
    zt_z80_push(z,0x0A9Eu); goto L_01D1;
L_0A9E:
    CHK(0x0A9Eu);
    z->t+=7; /* ld (hl),a */
    zt_z80_wr(z,HL,(uint8_t)(z->a));
    goto L_0A9F;
L_0A9F:
    CHK(0x0A9Fu);
    z->t+=6; /* inc hl */
    {uint16_t v_=(uint16_t)(HL+1u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0AA0;
L_0AA0:
    CHK(0x0AA0u);
    z->t+=13; /* djnz $0A9B */
    z->b=(uint8_t)(z->b-1u); if(z->b) goto L_0A9B; z->t-=5;
L_0AA2:
    CHK(0x0AA2u);
    z->t+=10; /* jp $08F7 */
    goto L_08F7;
L_0AB1:
    CHK(0x0AB1u);
    z->t+=14; /* ld ix,$1B80 */
    z->ix=(uint16_t)(0x1B80u);
    goto L_0AB5;
L_0AB5:
    CHK(0x0AB5u);
    z->t+=7; /* ld b,$10 */
    z->b=(uint8_t)(0x10u);
    goto L_0AB7;
L_0AB7:
    CHK(0x0AB7u);
    z->t+=10; /* ld de,$0020 */
    {uint16_t v_=(uint16_t)(0x0020u); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_0ABA;
L_0ABA:
    CHK(0x0ABAu);
    z->t+=23; /* res 4,(ix+6) */
    {uint16_t a_=(uint16_t)(z->ix+(6)); uint8_t r_=(uint8_t)(zt_z80_rd(z,a_)&(uint8_t)~(1u<<4)); zt_z80_wr(z,a_,r_); }
    goto L_0ABE;
L_0ABE:
    CHK(0x0ABEu);
    z->t+=15; /* add ix,de */
    z->ix=(uint16_t)(zt_z80_add16(z,z->ix,DE));
    goto L_0AC0;
L_0AC0:
    CHK(0x0AC0u);
    z->t+=4; /* dec b */
    z->b=(uint8_t)(zt_z80_dec8(z,z->b));
    goto L_0AC1;
L_0AC1:
    CHK(0x0AC1u);
    z->t+=12; /* jr nz,$0ABA */
    if(!(z->f&ZF_Z)) goto L_0ABA;
    z->t-=5;
    goto L_0AC3;
L_0AC3:
    CHK(0x0AC3u);
    z->t+=17; /* call $0CFB */
    zt_z80_push(z,0x0AC6u); goto L_0CFB;
L_0AC6:
    CHK(0x0AC6u);
    z->t+=10; /* jp $08F7 */
    goto L_08F7;
L_0AC9:
    CHK(0x0AC9u);
    z->t+=17; /* call $0B89 */
    zt_z80_push(z,0x0ACCu); goto L_0B89;
L_0ACC:
    CHK(0x0ACCu);
    z->t+=10; /* jp $08F7 */
    goto L_08F7;
L_0ACF:
    CHK(0x0ACFu);
    z->t+=17; /* call $08A5 */
    zt_z80_push(z,0x0AD2u); goto L_08A5;
L_0AD2:
    CHK(0x0AD2u);
    z->t+=17; /* call $01D1 */
    zt_z80_push(z,0x0AD5u); goto L_01D1;
L_0AD5:
    CHK(0x0AD5u);
    z->t+=4; /* or a */
    zt_z80_alu(z,6,z->a);
    goto L_0AD6;
L_0AD6:
    CHK(0x0AD6u);
    z->t+=12; /* jr z,$0ADF */
    if((z->f&ZF_Z)) goto L_0ADF;
    z->t-=5;
    goto L_0AD8;
L_0AD8:
    CHK(0x0AD8u);
    z->t+=23; /* set 7,(ix+6) */
    {uint16_t a_=(uint16_t)(z->ix+(6)); uint8_t r_=(uint8_t)(zt_z80_rd(z,a_)|(1u<<7)); zt_z80_wr(z,a_,r_); }
    goto L_0ADC;
L_0ADC:
    CHK(0x0ADCu);
    z->t+=10; /* jp $08F7 */
    goto L_08F7;
L_0ADF:
    CHK(0x0ADFu);
    z->t+=23; /* res 7,(ix+6) */
    {uint16_t a_=(uint16_t)(z->ix+(6)); uint8_t r_=(uint8_t)(zt_z80_rd(z,a_)&(uint8_t)~(1u<<7)); zt_z80_wr(z,a_,r_); }
    goto L_0AE3;
L_0AE3:
    CHK(0x0AE3u);
    z->t+=10; /* jp $08F7 */
    goto L_08F7;
L_0AE6:
    CHK(0x0AE6u);
    z->t+=17; /* call $08A5 */
    zt_z80_push(z,0x0AE9u); goto L_08A5;
L_0AE9:
    CHK(0x0AE9u);
    z->t+=17; /* call $01D1 */
    zt_z80_push(z,0x0AECu); goto L_01D1;
L_0AEC:
    CHK(0x0AECu);
    z->t+=19; /* ld (ix+28),a */
    zt_z80_wr(z,(uint16_t)(z->ix+(28)),z->a);
    goto L_0AEF;
L_0AEF:
    CHK(0x0AEFu);
    z->t+=10; /* jp $08F7 */
    goto L_08F7;
L_0AF2:
    CHK(0x0AF2u);
    z->t+=14; /* ld ix,$1B80 */
    z->ix=(uint16_t)(0x1B80u);
    goto L_0AF6;
L_0AF6:
    CHK(0x0AF6u);
    z->t+=10; /* ld de,$0020 */
    {uint16_t v_=(uint16_t)(0x0020u); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_0AF9;
L_0AF9:
    CHK(0x0AF9u);
    z->t+=7; /* ld b,$10 */
    z->b=(uint8_t)(0x10u);
    goto L_0AFB;
L_0AFB:
    CHK(0x0AFBu);
    z->t+=19; /* ld (ix+6),$00 */
    zt_z80_wr(z,(uint16_t)(z->ix+(6)),0x00u);
    goto L_0AFF;
L_0AFF:
    CHK(0x0AFFu);
    z->t+=19; /* ld (ix+11),$00 */
    zt_z80_wr(z,(uint16_t)(z->ix+(11)),0x00u);
    goto L_0B03;
L_0B03:
    CHK(0x0B03u);
    z->t+=19; /* ld (ix+12),$00 */
    zt_z80_wr(z,(uint16_t)(z->ix+(12)),0x00u);
    goto L_0B07;
L_0B07:
    CHK(0x0B07u);
    z->t+=15; /* add ix,de */
    z->ix=(uint16_t)(zt_z80_add16(z,z->ix,DE));
    goto L_0B09;
L_0B09:
    CHK(0x0B09u);
    z->t+=4; /* dec b */
    z->b=(uint8_t)(zt_z80_dec8(z,z->b));
    goto L_0B0A;
L_0B0A:
    CHK(0x0B0Au);
    z->t+=12; /* jr nz,$0AFB */
    if(!(z->f&ZF_Z)) goto L_0AFB;
    z->t-=5;
    goto L_0B0C;
L_0B0C:
    CHK(0x0B0Cu);
    z->t+=17; /* call $0CFB */
    zt_z80_push(z,0x0B0Fu); goto L_0CFB;
L_0B0F:
    CHK(0x0B0Fu);
    z->t+=10; /* jp $08F7 */
    goto L_08F7;
L_0B12:
    CHK(0x0B12u);
    z->t+=17; /* call $01D1 */
    zt_z80_push(z,0x0B15u); goto L_01D1;
L_0B15:
    CHK(0x0B15u);
    z->t+=4; /* ld c,a */
    z->c=(uint8_t)(z->a);
    goto L_0B16;
L_0B16:
    CHK(0x0B16u);
    z->t+=17; /* call $01D1 */
    zt_z80_push(z,0x0B19u); goto L_01D1;
L_0B19:
    CHK(0x0B19u);
    z->t+=4; /* ld h,a */
    z->h=(uint8_t)(z->a);
    goto L_0B1A;
L_0B1A:
    CHK(0x0B1Au);
    z->t+=17; /* call $01D1 */
    zt_z80_push(z,0x0B1Du); goto L_01D1;
L_0B1D:
    CHK(0x0B1Du);
    z->t+=4; /* ld l,a */
    z->l=(uint8_t)(z->a);
    goto L_0B1E;
L_0B1E:
    CHK(0x0B1Eu);
    z->t+=14; /* ld ix,$1B80 */
    z->ix=(uint16_t)(0x1B80u);
    goto L_0B22;
L_0B22:
    CHK(0x0B22u);
    z->t+=10; /* ld de,$0020 */
    {uint16_t v_=(uint16_t)(0x0020u); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_0B25;
L_0B25:
    CHK(0x0B25u);
    z->t+=7; /* ld b,$10 */
    z->b=(uint8_t)(0x10u);
    goto L_0B27;
L_0B27:
    CHK(0x0B27u);
    z->t+=20; /* bit 0,(ix+6) */
    zt_z80_bit(z,0,zt_z80_rd(z,(uint16_t)(z->ix+(6))));
    goto L_0B2B;
L_0B2B:
    CHK(0x0B2Bu);
    z->t+=12; /* jr z,$0B47 */
    if((z->f&ZF_Z)) goto L_0B47;
    z->t-=5;
    goto L_0B2D;
L_0B2D:
    CHK(0x0B2Du);
    z->t+=19; /* ld a,(ix+14) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(14))));
    goto L_0B30;
L_0B30:
    CHK(0x0B30u);
    z->t+=4; /* cp c */
    zt_z80_alu(z,7,z->c);
    goto L_0B31;
L_0B31:
    CHK(0x0B31u);
    z->t+=12; /* jr nz,$0B47 */
    if(!(z->f&ZF_Z)) goto L_0B47;
    z->t-=5;
    goto L_0B33;
L_0B33:
    CHK(0x0B33u);
    z->t+=19; /* ld a,(ix+15) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(15))));
    goto L_0B36;
L_0B36:
    CHK(0x0B36u);
    z->t+=4; /* cp h */
    zt_z80_alu(z,7,z->h);
    goto L_0B37;
L_0B37:
    CHK(0x0B37u);
    z->t+=12; /* jr nz,$0B47 */
    if(!(z->f&ZF_Z)) goto L_0B47;
    z->t-=5;
    goto L_0B39;
L_0B39:
    CHK(0x0B39u);
    z->t+=8; /* bit 0,l */
    zt_z80_bit(z,0,z->l);
    goto L_0B3B;
L_0B3B:
    CHK(0x0B3Bu);
    z->t+=12; /* jr nz,$0B43 */
    if(!(z->f&ZF_Z)) goto L_0B43;
    z->t-=5;
    goto L_0B3D;
L_0B3D:
    CHK(0x0B3Du);
    z->t+=23; /* res 1,(ix+6) */
    {uint16_t a_=(uint16_t)(z->ix+(6)); uint8_t r_=(uint8_t)(zt_z80_rd(z,a_)&(uint8_t)~(1u<<1)); zt_z80_wr(z,a_,r_); }
    goto L_0B41;
L_0B41:
    CHK(0x0B41u);
    z->t+=12; /* jr $0B47 */
    goto L_0B47;
L_0B43:
    CHK(0x0B43u);
    z->t+=23; /* set 1,(ix+6) */
    {uint16_t a_=(uint16_t)(z->ix+(6)); uint8_t r_=(uint8_t)(zt_z80_rd(z,a_)|(1u<<1)); zt_z80_wr(z,a_,r_); }
    goto L_0B47;
L_0B47:
    CHK(0x0B47u);
    z->t+=4; /* dec b */
    z->b=(uint8_t)(zt_z80_dec8(z,z->b));
    goto L_0B48;
L_0B48:
    CHK(0x0B48u);
    z->t+=10; /* jp z,$08F7 */
    if((z->f&ZF_Z)) goto L_08F7;
    goto L_0B4B;
L_0B4B:
    CHK(0x0B4Bu);
    z->t+=15; /* add ix,de */
    z->ix=(uint16_t)(zt_z80_add16(z,z->ix,DE));
    goto L_0B4D;
L_0B4D:
    CHK(0x0B4Du);
    z->t+=12; /* jr $0B27 */
    goto L_0B27;
L_0B4F:
    CHK(0x0B4Fu);
    z->t+=17; /* call $01D1 */
    zt_z80_push(z,0x0B52u); goto L_01D1;
L_0B52:
    CHK(0x0B52u);
    z->t+=17; /* call $1153 */
    zt_z80_push(z,0x0B55u); goto L_1153;
L_0B55:
    CHK(0x0B55u);
    z->t+=17; /* call $01D1 */
    zt_z80_push(z,0x0B58u); goto L_01D1;
L_0B58:
    CHK(0x0B58u);
    z->t+=4; /* ld b,a */
    z->b=(uint8_t)(z->a);
    goto L_0B59;
L_0B59:
    CHK(0x0B59u);
    z->t+=7; /* ld a,(hl) */
    z->a=(uint8_t)(zt_z80_rd(z,HL));
    goto L_0B5A;
L_0B5A:
    CHK(0x0B5Au);
    z->t+=7; /* cp $01 */
    zt_z80_alu(z,7,0x01u);
    goto L_0B5C;
L_0B5C:
    CHK(0x0B5Cu);
    z->t+=10; /* jp nz,$08F7 */
    if(!(z->f&ZF_Z)) goto L_08F7;
    goto L_0B5F;
L_0B5F:
    CHK(0x0B5Fu);
    z->t+=6; /* inc hl */
    {uint16_t v_=(uint16_t)(HL+1u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0B60;
L_0B60:
    CHK(0x0B60u);
    z->t+=7; /* ld (hl),b */
    zt_z80_wr(z,HL,(uint8_t)(z->b));
    goto L_0B61;
L_0B61:
    CHK(0x0B61u);
    z->t+=10; /* jp $08F7 */
    goto L_08F7;
L_0B64:
    CHK(0x0B64u);
    z->t+=17; /* call $01D1 */
    zt_z80_push(z,0x0B67u); goto L_01D1;
L_0B67:
    CHK(0x0B67u);
    z->t+=7; /* ld d,$00 */
    z->d=(uint8_t)(0x00u);
    goto L_0B69;
L_0B69:
    CHK(0x0B69u);
    z->t+=4; /* ld e,a */
    z->e=(uint8_t)(z->a);
    goto L_0B6A;
L_0B6A:
    CHK(0x0B6Au);
    z->t+=10; /* ld hl,$1B22 */
    {uint16_t v_=(uint16_t)(0x1B22u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0B6D;
L_0B6D:
    CHK(0x0B6Du);
    z->t+=11; /* add hl,de */
    {uint16_t v_=(uint16_t)(zt_z80_add16(z,HL,DE)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0B6E;
L_0B6E:
    CHK(0x0B6Eu);
    z->t+=17; /* call $01D1 */
    zt_z80_push(z,0x0B71u); goto L_01D1;
L_0B71:
    CHK(0x0B71u);
    z->t+=7; /* ld (hl),a */
    zt_z80_wr(z,HL,(uint8_t)(z->a));
    goto L_0B72;
L_0B72:
    CHK(0x0B72u);
    z->t+=10; /* jp $08F7 */
    goto L_08F7;
L_0B75:
    CHK(0x0B75u);
    z->t+=17; /* call $08A5 */
    zt_z80_push(z,0x0B78u); goto L_08A5;
L_0B78:
    CHK(0x0B78u);
    z->t+=23; /* set 5,(ix+6) */
    {uint16_t a_=(uint16_t)(z->ix+(6)); uint8_t r_=(uint8_t)(zt_z80_rd(z,a_)|(1u<<5)); zt_z80_wr(z,a_,r_); }
    goto L_0B7C;
L_0B7C:
    CHK(0x0B7Cu);
    z->t+=10; /* jp $08F7 */
    goto L_08F7;
L_0B7F:
    CHK(0x0B7Fu);
    z->t+=17; /* call $08A5 */
    zt_z80_push(z,0x0B82u); goto L_08A5;
L_0B82:
    CHK(0x0B82u);
    z->t+=23; /* res 5,(ix+6) */
    {uint16_t a_=(uint16_t)(z->ix+(6)); uint8_t r_=(uint8_t)(zt_z80_rd(z,a_)&(uint8_t)~(1u<<5)); zt_z80_wr(z,a_,r_); }
    goto L_0B86;
L_0B86:
    CHK(0x0B86u);
    z->t+=10; /* jp $08F7 */
    goto L_08F7;
L_0B89:
    CHK(0x0B89u);
    z->t+=14; /* ld ix,$1B80 */
    z->ix=(uint16_t)(0x1B80u);
    goto L_0B8D;
L_0B8D:
    CHK(0x0B8Du);
    z->t+=7; /* ld b,$10 */
    z->b=(uint8_t)(0x10u);
    goto L_0B8F;
L_0B8F:
    CHK(0x0B8Fu);
    z->t+=10; /* ld de,$0020 */
    {uint16_t v_=(uint16_t)(0x0020u); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_0B92;
L_0B92:
    CHK(0x0B92u);
    z->t+=20; /* bit 5,(ix+6) */
    zt_z80_bit(z,5,zt_z80_rd(z,(uint16_t)(z->ix+(6))));
    goto L_0B96;
L_0B96:
    CHK(0x0B96u);
    z->t+=12; /* jr nz,$0BA2 */
    if(!(z->f&ZF_Z)) goto L_0BA2;
    z->t-=5;
    goto L_0B98;
L_0B98:
    CHK(0x0B98u);
    z->t+=20; /* bit 0,(ix+6) */
    zt_z80_bit(z,0,zt_z80_rd(z,(uint16_t)(z->ix+(6))));
    goto L_0B9C;
L_0B9C:
    CHK(0x0B9Cu);
    z->t+=12; /* jr z,$0BA2 */
    if((z->f&ZF_Z)) goto L_0BA2;
    z->t-=5;
    goto L_0B9E;
L_0B9E:
    CHK(0x0B9Eu);
    z->t+=23; /* set 4,(ix+6) */
    {uint16_t a_=(uint16_t)(z->ix+(6)); uint8_t r_=(uint8_t)(zt_z80_rd(z,a_)|(1u<<4)); zt_z80_wr(z,a_,r_); }
    goto L_0BA2;
L_0BA2:
    CHK(0x0BA2u);
    z->t+=4; /* dec b */
    z->b=(uint8_t)(zt_z80_dec8(z,z->b));
    goto L_0BA3;
L_0BA3:
    CHK(0x0BA3u);
    z->t+=11; /* ret z */
    if((z->f&ZF_Z)){ z->pc=zt_z80_pop(z); goto dispatch; } z->t-=6;
    goto L_0BA4;
L_0BA4:
    CHK(0x0BA4u);
    z->t+=15; /* add ix,de */
    z->ix=(uint16_t)(zt_z80_add16(z,z->ix,DE));
    goto L_0BA6;
L_0BA6:
    CHK(0x0BA6u);
    z->t+=12; /* jr $0B92 */
    goto L_0B92;
L_0BA8:
    CHK(0x0BA8u);
    z->t+=17; /* call $08A5 */
    zt_z80_push(z,0x0BABu); goto L_08A5;
L_0BAB:
    CHK(0x0BABu);
    z->t+=17; /* call $01D1 */
    zt_z80_push(z,0x0BAEu); goto L_01D1;
L_0BAE:
    CHK(0x0BAEu);
    z->t+=19; /* ld (ix+30),a */
    zt_z80_wr(z,(uint16_t)(z->ix+(30)),z->a);
    goto L_0BB1;
L_0BB1:
    CHK(0x0BB1u);
    z->t+=10; /* jp $08F7 */
    goto L_08F7;
L_0BB4:
    CHK(0x0BB4u);
    z->t+=17; /* call $01D1 */
    zt_z80_push(z,0x0BB7u); goto L_01D1;
L_0BB7:
    CHK(0x0BB7u);
    z->t+=13; /* ld ($15D1),a */
    zt_z80_wr(z,0x15D1u,z->a);
    goto L_0BBA;
L_0BBA:
    CHK(0x0BBAu);
    z->t+=10; /* jp $08F7 */
    goto L_08F7;
L_0BDF:
    CHK(0x0BDFu);
    z->t+=7; /* ld d,$00 */
    z->d=(uint8_t)(0x00u);
    goto L_0BE1;
L_0BE1:
    CHK(0x0BE1u);
    z->t+=13; /* ld ($0BDE),a */
    zt_z80_wr(z,0x0BDEu,z->a);
    goto L_0BE4;
L_0BE4:
    CHK(0x0BE4u);
    z->t+=4; /* ld e,a */
    z->e=(uint8_t)(z->a);
    goto L_0BE5;
L_0BE5:
    CHK(0x0BE5u);
    z->t+=8; /* sla e */
    z->e=(uint8_t)(zt_z80_rot(z,4,z->e));
    goto L_0BE7;
L_0BE7:
    CHK(0x0BE7u);
    z->t+=8; /* rl d */
    z->d=(uint8_t)(zt_z80_rot(z,2,z->d));
    goto L_0BE9;
L_0BE9:
    CHK(0x0BE9u);
    z->t+=16; /* ld hl,($0AAB) */
    {uint16_t v_=(uint16_t)(zt_z80_rd16(z,0x0AABu)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0BEC;
L_0BEC:
    CHK(0x0BECu);
    z->t+=13; /* ld a,($0AAD) */
    z->a=zt_z80_rd(z,0x0AADu);
    goto L_0BEF;
L_0BEF:
    CHK(0x0BEFu);
    z->t+=11; /* add hl,de */
    {uint16_t v_=(uint16_t)(zt_z80_add16(z,HL,DE)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0BF0;
L_0BF0:
    CHK(0x0BF0u);
    z->t+=7; /* adc a,$00 */
    zt_z80_alu(z,1,0x00u);
    goto L_0BF2;
L_0BF2:
    CHK(0x0BF2u);
    z->t+=7; /* ld c,$02 */
    z->c=(uint8_t)(0x02u);
    goto L_0BF4;
L_0BF4:
    CHK(0x0BF4u);
    z->t+=10; /* ld de,$0BBD */
    {uint16_t v_=(uint16_t)(0x0BBDu); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_0BF7;
L_0BF7:
    CHK(0x0BF7u);
    z->t+=17; /* call $01F9 */
    zt_z80_push(z,0x0BFAu); goto L_01F9;
L_0BFA:
    CHK(0x0BFAu);
    z->t+=20; /* ld de,($0BBD) */
    {uint16_t v_=(uint16_t)(zt_z80_rd16(z,0x0BBDu)); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_0BFE;
L_0BFE:
    CHK(0x0BFEu);
    z->t+=16; /* ld hl,($0AAB) */
    {uint16_t v_=(uint16_t)(zt_z80_rd16(z,0x0AABu)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0C01;
L_0C01:
    CHK(0x0C01u);
    z->t+=13; /* ld a,($0AAD) */
    z->a=zt_z80_rd(z,0x0AADu);
    goto L_0C04;
L_0C04:
    CHK(0x0C04u);
    z->t+=11; /* add hl,de */
    {uint16_t v_=(uint16_t)(zt_z80_add16(z,HL,DE)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0C05;
L_0C05:
    CHK(0x0C05u);
    z->t+=7; /* adc a,$00 */
    zt_z80_alu(z,1,0x00u);
    goto L_0C07;
L_0C07:
    CHK(0x0C07u);
    z->t+=7; /* ld c,$21 */
    z->c=(uint8_t)(0x21u);
    goto L_0C09;
L_0C09:
    CHK(0x0C09u);
    z->t+=10; /* ld de,$0BBD */
    {uint16_t v_=(uint16_t)(0x0BBDu); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_0C0C;
L_0C0C:
    CHK(0x0C0Cu);
    z->t+=17; /* call $01F9 */
    zt_z80_push(z,0x0C0Fu); goto L_01F9;
L_0C0F:
    CHK(0x0C0Fu);
    z->t+=13; /* ld a,($0BBD) */
    z->a=zt_z80_rd(z,0x0BBDu);
    goto L_0C12;
L_0C12:
    CHK(0x0C12u);
    z->t+=4; /* or a */
    zt_z80_alu(z,6,z->a);
    goto L_0C13;
L_0C13:
    CHK(0x0C13u);
    z->t+=11; /* ret z */
    if((z->f&ZF_Z)){ z->pc=zt_z80_pop(z); goto dispatch; } z->t-=6;
    goto L_0C14;
L_0C14:
    CHK(0x0C14u);
    z->t+=14; /* ld ix,$1B80 */
    z->ix=(uint16_t)(0x1B80u);
    goto L_0C18;
L_0C18:
    CHK(0x0C18u);
    z->t+=14; /* ld iy,$0F78 */
    z->iy=(uint16_t)(0x0F78u);
    goto L_0C1C;
L_0C1C:
    CHK(0x0C1Cu);
    z->t+=10; /* ld de,$0020 */
    {uint16_t v_=(uint16_t)(0x0020u); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_0C1F;
L_0C1F:
    CHK(0x0C1Fu);
    z->t+=7; /* ld c,$00 */
    z->c=(uint8_t)(0x00u);
    goto L_0C21;
L_0C21:
    CHK(0x0C21u);
    z->t+=10; /* ld hl,$0BBE */
    {uint16_t v_=(uint16_t)(0x0BBEu); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0C24;
L_0C24:
    CHK(0x0C24u);
    z->t+=7; /* ld b,$10 */
    z->b=(uint8_t)(0x10u);
    goto L_0C26;
L_0C26:
    CHK(0x0C26u);
    z->t+=19; /* ld a,(ix+6) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(6))));
    goto L_0C29;
L_0C29:
    CHK(0x0C29u);
    z->t+=7; /* and $21 */
    zt_z80_alu(z,4,0x21u);
    goto L_0C2B;
L_0C2B:
    CHK(0x0C2Bu);
    z->t+=12; /* jr nz,$0C98 */
    if(!(z->f&ZF_Z)) goto L_0C98;
    z->t-=5;
    goto L_0C2D;
L_0C2D:
    CHK(0x0C2Du);
    z->t+=19; /* ld (ix+6),$11 */
    zt_z80_wr(z,(uint16_t)(z->ix+(6)),0x11u);
    goto L_0C31;
L_0C31:
    CHK(0x0C31u);
    z->t+=13; /* ld a,($0AAB) */
    z->a=zt_z80_rd(z,0x0AABu);
    goto L_0C34;
L_0C34:
    CHK(0x0C34u);
    z->t+=7; /* add a,(hl) */
    zt_z80_alu(z,0,zt_z80_rd(z,HL));
    goto L_0C35;
L_0C35:
    CHK(0x0C35u);
    z->t+=6; /* inc hl */
    {uint16_t v_=(uint16_t)(HL+1u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0C36;
L_0C36:
    CHK(0x0C36u);
    z->t+=19; /* ld (ix+3),a */
    zt_z80_wr(z,(uint16_t)(z->ix+(3)),z->a);
    goto L_0C39;
L_0C39:
    CHK(0x0C39u);
    z->t+=13; /* ld a,($0AAC) */
    z->a=zt_z80_rd(z,0x0AACu);
    goto L_0C3C;
L_0C3C:
    CHK(0x0C3Cu);
    z->t+=7; /* adc a,(hl) */
    zt_z80_alu(z,1,zt_z80_rd(z,HL));
    goto L_0C3D;
L_0C3D:
    CHK(0x0C3Du);
    z->t+=6; /* inc hl */
    {uint16_t v_=(uint16_t)(HL+1u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0C3E;
L_0C3E:
    CHK(0x0C3Eu);
    z->t+=19; /* ld (ix+4),a */
    zt_z80_wr(z,(uint16_t)(z->ix+(4)),z->a);
    goto L_0C41;
L_0C41:
    CHK(0x0C41u);
    z->t+=13; /* ld a,($0AAD) */
    z->a=zt_z80_rd(z,0x0AADu);
    goto L_0C44;
L_0C44:
    CHK(0x0C44u);
    z->t+=7; /* adc a,$00 */
    zt_z80_alu(z,1,0x00u);
    goto L_0C46;
L_0C46:
    CHK(0x0C46u);
    z->t+=19; /* ld (ix+5),a */
    zt_z80_wr(z,(uint16_t)(z->ix+(5)),z->a);
    goto L_0C49;
L_0C49:
    CHK(0x0C49u);
    z->t+=19; /* ld (ix+0),$FF */
    zt_z80_wr(z,(uint16_t)(z->ix+(0)),0xFFu);
    goto L_0C4D;
L_0C4D:
    CHK(0x0C4Du);
    z->t+=19; /* ld (ix+1),$FF */
    zt_z80_wr(z,(uint16_t)(z->ix+(1)),0xFFu);
    goto L_0C51;
L_0C51:
    CHK(0x0C51u);
    z->t+=19; /* ld (ix+2),$FF */
    zt_z80_wr(z,(uint16_t)(z->ix+(2)),0xFFu);
    goto L_0C55;
L_0C55:
    CHK(0x0C55u);
    z->t+=19; /* ld (ix+7),$FF */
    zt_z80_wr(z,(uint16_t)(z->ix+(7)),0xFFu);
    goto L_0C59;
L_0C59:
    CHK(0x0C59u);
    z->t+=19; /* ld (ix+8),$FF */
    zt_z80_wr(z,(uint16_t)(z->ix+(8)),0xFFu);
    goto L_0C5D;
L_0C5D:
    CHK(0x0C5Du);
    z->t+=13; /* ld a,($0BDE) */
    z->a=zt_z80_rd(z,0x0BDEu);
    goto L_0C60;
L_0C60:
    CHK(0x0C60u);
    z->t+=19; /* ld (ix+14),a */
    zt_z80_wr(z,(uint16_t)(z->ix+(14)),z->a);
    goto L_0C63;
L_0C63:
    CHK(0x0C63u);
    z->t+=19; /* ld (ix+15),c */
    zt_z80_wr(z,(uint16_t)(z->ix+(15)),z->c);
    goto L_0C66;
L_0C66:
    CHK(0x0C66u);
    z->t+=19; /* ld (ix+16),$00 */
    zt_z80_wr(z,(uint16_t)(z->ix+(16)),0x00u);
    goto L_0C6A;
L_0C6A:
    CHK(0x0C6Au);
    z->t+=19; /* ld (ix+19),$00 */
    zt_z80_wr(z,(uint16_t)(z->ix+(19)),0x00u);
    goto L_0C6E;
L_0C6E:
    CHK(0x0C6Eu);
    z->t+=19; /* ld (ix+22),$00 */
    zt_z80_wr(z,(uint16_t)(z->ix+(22)),0x00u);
    goto L_0C72;
L_0C72:
    CHK(0x0C72u);
    z->t+=19; /* ld (ix+25),$00 */
    zt_z80_wr(z,(uint16_t)(z->ix+(25)),0x00u);
    goto L_0C76;
L_0C76:
    CHK(0x0C76u);
    z->t+=19; /* ld (ix+29),$00 */
    zt_z80_wr(z,(uint16_t)(z->ix+(29)),0x00u);
    goto L_0C7A;
L_0C7A:
    CHK(0x0C7Au);
    z->t+=19; /* ld (ix+28),$00 */
    zt_z80_wr(z,(uint16_t)(z->ix+(28)),0x00u);
    goto L_0C7E;
L_0C7E:
    CHK(0x0C7Eu);
    z->t+=19; /* ld (ix+30),$00 */
    zt_z80_wr(z,(uint16_t)(z->ix+(30)),0x00u);
    goto L_0C82;
L_0C82:
    CHK(0x0C82u);
    z->t+=19; /* ld (iy+32),$00 */
    zt_z80_wr(z,(uint16_t)(z->iy+(32)),0x00u);
    goto L_0C86;
L_0C86:
    CHK(0x0C86u);
    z->t+=19; /* ld (iy+48),$00 */
    zt_z80_wr(z,(uint16_t)(z->iy+(48)),0x00u);
    goto L_0C8A;
L_0C8A:
    CHK(0x0C8Au);
    z->t+=19; /* ld (iy+0),$00 */
    zt_z80_wr(z,(uint16_t)(z->iy+(0)),0x00u);
    goto L_0C8E;
L_0C8E:
    CHK(0x0C8Eu);
    z->t+=19; /* ld (iy+16),$00 */
    zt_z80_wr(z,(uint16_t)(z->iy+(16)),0x00u);
    goto L_0C92;
L_0C92:
    CHK(0x0C92u);
    z->t+=4; /* inc c */
    z->c=(uint8_t)(zt_z80_inc8(z,z->c));
    goto L_0C93;
L_0C93:
    CHK(0x0C93u);
    z->t+=13; /* ld a,($0BBD) */
    z->a=zt_z80_rd(z,0x0BBDu);
    goto L_0C96;
L_0C96:
    CHK(0x0C96u);
    z->t+=4; /* cp c */
    zt_z80_alu(z,7,z->c);
    goto L_0C97;
L_0C97:
    CHK(0x0C97u);
    z->t+=11; /* ret z */
    if((z->f&ZF_Z)){ z->pc=zt_z80_pop(z); goto dispatch; } z->t-=6;
    goto L_0C98;
L_0C98:
    CHK(0x0C98u);
    z->t+=4; /* dec b */
    z->b=(uint8_t)(zt_z80_dec8(z,z->b));
    goto L_0C99;
L_0C99:
    CHK(0x0C99u);
    z->t+=11; /* ret z */
    if((z->f&ZF_Z)){ z->pc=zt_z80_pop(z); goto dispatch; } z->t-=6;
    goto L_0C9A;
L_0C9A:
    CHK(0x0C9Au);
    z->t+=15; /* add ix,de */
    z->ix=(uint16_t)(zt_z80_add16(z,z->ix,DE));
    goto L_0C9C;
L_0C9C:
    CHK(0x0C9Cu);
    z->t+=10; /* inc iy */
    z->iy=(uint16_t)(z->iy+1u);
    goto L_0C9E;
L_0C9E:
    CHK(0x0C9Eu);
    z->t+=12; /* jr $0C26 */
    goto L_0C26;
L_0CA0:
    CHK(0x0CA0u);
    z->t+=14; /* ld ix,$1B80 */
    z->ix=(uint16_t)(0x1B80u);
    goto L_0CA4;
L_0CA4:
    CHK(0x0CA4u);
    z->t+=10; /* ld de,$0020 */
    {uint16_t v_=(uint16_t)(0x0020u); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_0CA7;
L_0CA7:
    CHK(0x0CA7u);
    z->t+=7; /* ld b,$10 */
    z->b=(uint8_t)(0x10u);
    goto L_0CA9;
L_0CA9:
    CHK(0x0CA9u);
    z->t+=20; /* bit 0,(ix+6) */
    zt_z80_bit(z,0,zt_z80_rd(z,(uint16_t)(z->ix+(6))));
    goto L_0CAD;
L_0CAD:
    CHK(0x0CADu);
    z->t+=12; /* jr z,$0CCA */
    if((z->f&ZF_Z)) goto L_0CCA;
    z->t-=5;
    goto L_0CAF;
L_0CAF:
    CHK(0x0CAFu);
    z->t+=20; /* bit 5,(ix+6) */
    zt_z80_bit(z,5,zt_z80_rd(z,(uint16_t)(z->ix+(6))));
    goto L_0CB3;
L_0CB3:
    CHK(0x0CB3u);
    z->t+=12; /* jr nz,$0CCA */
    if(!(z->f&ZF_Z)) goto L_0CCA;
    z->t-=5;
    goto L_0CB5;
L_0CB5:
    CHK(0x0CB5u);
    z->t+=7; /* cp $FF */
    zt_z80_alu(z,7,0xFFu);
    goto L_0CB7;
L_0CB7:
    CHK(0x0CB7u);
    z->t+=12; /* jr z,$0CBE */
    if((z->f&ZF_Z)) goto L_0CBE;
    z->t-=5;
    goto L_0CB9;
L_0CB9:
    CHK(0x0CB9u);
    z->t+=19; /* cp (ix+14) */
    zt_z80_alu(z,7,zt_z80_rd(z,(uint16_t)(z->ix+(14))));
    goto L_0CBC;
L_0CBC:
    CHK(0x0CBCu);
    z->t+=12; /* jr nz,$0CCA */
    if(!(z->f&ZF_Z)) goto L_0CCA;
    z->t-=5;
    goto L_0CBE;
L_0CBE:
    CHK(0x0CBEu);
    z->t+=19; /* ld (ix+6),$00 */
    zt_z80_wr(z,(uint16_t)(z->ix+(6)),0x00u);
    goto L_0CC2;
L_0CC2:
    CHK(0x0CC2u);
    z->t+=19; /* ld (ix+11),$00 */
    zt_z80_wr(z,(uint16_t)(z->ix+(11)),0x00u);
    goto L_0CC6;
L_0CC6:
    CHK(0x0CC6u);
    z->t+=19; /* ld (ix+12),$00 */
    zt_z80_wr(z,(uint16_t)(z->ix+(12)),0x00u);
    goto L_0CCA;
L_0CCA:
    CHK(0x0CCAu);
    z->t+=15; /* add ix,de */
    z->ix=(uint16_t)(zt_z80_add16(z,z->ix,DE));
    goto L_0CCC;
L_0CCC:
    CHK(0x0CCCu);
    z->t+=4; /* dec b */
    z->b=(uint8_t)(zt_z80_dec8(z,z->b));
    goto L_0CCD;
L_0CCD:
    CHK(0x0CCDu);
    z->t+=12; /* jr nz,$0CA9 */
    if(!(z->f&ZF_Z)) goto L_0CA9;
    z->t-=5;
    goto L_0CCF;
L_0CCF:
    CHK(0x0CCFu);
    z->t+=17; /* call $0CFB */
    zt_z80_push(z,0x0CD2u); goto L_0CFB;
L_0CD2:
    CHK(0x0CD2u);
    z->t+=10; /* ret */
    z->pc=zt_z80_pop(z); goto dispatch;
L_0CD3:
    CHK(0x0CD3u);
    z->t+=14; /* ld ix,$1B80 */
    z->ix=(uint16_t)(0x1B80u);
    goto L_0CD7;
L_0CD7:
    CHK(0x0CD7u);
    z->t+=10; /* ld de,$0020 */
    {uint16_t v_=(uint16_t)(0x0020u); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_0CDA;
L_0CDA:
    CHK(0x0CDAu);
    z->t+=7; /* ld b,$10 */
    z->b=(uint8_t)(0x10u);
    goto L_0CDC;
L_0CDC:
    CHK(0x0CDCu);
    z->t+=20; /* bit 0,(ix+6) */
    zt_z80_bit(z,0,zt_z80_rd(z,(uint16_t)(z->ix+(6))));
    goto L_0CE0;
L_0CE0:
    CHK(0x0CE0u);
    z->t+=12; /* jr z,$0CF1 */
    if((z->f&ZF_Z)) goto L_0CF1;
    z->t-=5;
    goto L_0CE2;
L_0CE2:
    CHK(0x0CE2u);
    z->t+=20; /* bit 5,(ix+6) */
    zt_z80_bit(z,5,zt_z80_rd(z,(uint16_t)(z->ix+(6))));
    goto L_0CE6;
L_0CE6:
    CHK(0x0CE6u);
    z->t+=12; /* jr nz,$0CF1 */
    if(!(z->f&ZF_Z)) goto L_0CF1;
    z->t-=5;
    goto L_0CE8;
L_0CE8:
    CHK(0x0CE8u);
    z->t+=19; /* cp (ix+14) */
    zt_z80_alu(z,7,zt_z80_rd(z,(uint16_t)(z->ix+(14))));
    goto L_0CEB;
L_0CEB:
    CHK(0x0CEBu);
    z->t+=12; /* jr nz,$0CF1 */
    if(!(z->f&ZF_Z)) goto L_0CF1;
    z->t-=5;
    goto L_0CED;
L_0CED:
    CHK(0x0CEDu);
    z->t+=23; /* res 4,(ix+6) */
    {uint16_t a_=(uint16_t)(z->ix+(6)); uint8_t r_=(uint8_t)(zt_z80_rd(z,a_)&(uint8_t)~(1u<<4)); zt_z80_wr(z,a_,r_); }
    goto L_0CF1;
L_0CF1:
    CHK(0x0CF1u);
    z->t+=15; /* add ix,de */
    z->ix=(uint16_t)(zt_z80_add16(z,z->ix,DE));
    goto L_0CF3;
L_0CF3:
    CHK(0x0CF3u);
    z->t+=4; /* dec b */
    z->b=(uint8_t)(zt_z80_dec8(z,z->b));
    goto L_0CF4;
L_0CF4:
    CHK(0x0CF4u);
    z->t+=12; /* jr nz,$0CDC */
    if(!(z->f&ZF_Z)) goto L_0CDC;
    z->t-=5;
    goto L_0CF6;
L_0CF6:
    CHK(0x0CF6u);
    z->t+=17; /* call $0CFB */
    zt_z80_push(z,0x0CF9u); goto L_0CFB;
L_0CF9:
    CHK(0x0CF9u);
    z->t+=10; /* ret */
    z->pc=zt_z80_pop(z); goto dispatch;
L_0CFB:
    CHK(0x0CFBu);
    z->t+=14; /* ld ix,$1795 */
    z->ix=(uint16_t)(0x1795u);
    goto L_0CFF;
L_0CFF:
    CHK(0x0CFFu);
    z->t+=7; /* ld e,$00 */
    z->e=(uint8_t)(0x00u);
    goto L_0D01;
L_0D01:
    CHK(0x0D01u);
    z->t+=17; /* call $0D44 */
    zt_z80_push(z,0x0D04u); goto L_0D44;
L_0D04:
    CHK(0x0D04u);
    z->t+=14; /* ld ix,$17C0 */
    z->ix=(uint16_t)(0x17C0u);
    goto L_0D08;
L_0D08:
    CHK(0x0D08u);
    z->t+=7; /* ld e,$01 */
    z->e=(uint8_t)(0x01u);
    goto L_0D0A;
L_0D0A:
    CHK(0x0D0Au);
    z->t+=17; /* call $0D44 */
    zt_z80_push(z,0x0D0Du); goto L_0D44;
L_0D0D:
    CHK(0x0D0Du);
    z->t+=14; /* ld ix,$17D6 */
    z->ix=(uint16_t)(0x17D6u);
    goto L_0D11;
L_0D11:
    CHK(0x0D11u);
    z->t+=7; /* ld e,$01 */
    z->e=(uint8_t)(0x01u);
    goto L_0D13;
L_0D13:
    CHK(0x0D13u);
    z->t+=17; /* call $0D44 */
    zt_z80_push(z,0x0D16u); goto L_0D44;
L_0D16:
    CHK(0x0D16u);
    z->t+=14; /* ld iy,$0EAC */
    z->iy=(uint16_t)(0x0EACu);
    goto L_0D1A;
L_0D1A:
    CHK(0x0D1Au);
    z->t+=10; /* inc iy */
    z->iy=(uint16_t)(z->iy+1u);
    goto L_0D1C;
L_0D1C:
    CHK(0x0D1Cu);
    z->t+=19; /* ld a,(iy+0) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->iy+(0))));
    goto L_0D1F;
L_0D1F:
    CHK(0x0D1Fu);
    z->t+=8; /* bit 7,a */
    zt_z80_bit(z,7,z->a);
    goto L_0D21;
L_0D21:
    CHK(0x0D21u);
    z->t+=11; /* ret nz */
    if(!(z->f&ZF_Z)){ z->pc=zt_z80_pop(z); goto dispatch; } z->t-=6;
    goto L_0D22;
L_0D22:
    CHK(0x0D22u);
    z->t+=8; /* bit 6,a */
    zt_z80_bit(z,6,z->a);
    goto L_0D24;
L_0D24:
    CHK(0x0D24u);
    z->t+=12; /* jr nz,$0D1A */
    if(!(z->f&ZF_Z)) goto L_0D1A;
    z->t-=5;
    goto L_0D26;
L_0D26:
    CHK(0x0D26u);
    z->t+=7; /* ld b,$00 */
    z->b=(uint8_t)(0x00u);
    goto L_0D28;
L_0D28:
    CHK(0x0D28u);
    z->t+=8; /* sla a */
    z->a=(uint8_t)(zt_z80_rot(z,4,z->a));
    goto L_0D2A;
L_0D2A:
    CHK(0x0D2Au);
    z->t+=8; /* sla a */
    z->a=(uint8_t)(zt_z80_rot(z,4,z->a));
    goto L_0D2C;
L_0D2C:
    CHK(0x0D2Cu);
    z->t+=8; /* sla a */
    z->a=(uint8_t)(zt_z80_rot(z,4,z->a));
    goto L_0D2E;
L_0D2E:
    CHK(0x0D2Eu);
    z->t+=8; /* sla a */
    z->a=(uint8_t)(zt_z80_rot(z,4,z->a));
    goto L_0D30;
L_0D30:
    CHK(0x0D30u);
    z->t+=8; /* sla a */
    z->a=(uint8_t)(zt_z80_rot(z,4,z->a));
    goto L_0D32;
L_0D32:
    CHK(0x0D32u);
    z->t+=4; /* ld c,a */
    z->c=(uint8_t)(z->a);
    goto L_0D33;
L_0D33:
    CHK(0x0D33u);
    z->t+=8; /* rl b */
    z->b=(uint8_t)(zt_z80_rot(z,2,z->b));
    goto L_0D35;
L_0D35:
    CHK(0x0D35u);
    z->t+=10; /* ld hl,$1B86 */
    {uint16_t v_=(uint16_t)(0x1B86u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0D38;
L_0D38:
    CHK(0x0D38u);
    z->t+=11; /* add hl,bc */
    {uint16_t v_=(uint16_t)(zt_z80_add16(z,HL,BC)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0D39;
L_0D39:
    CHK(0x0D39u);
    z->t+=12; /* bit 4,(hl) */
    zt_z80_bit(z,4,zt_z80_rd(z,HL));
    goto L_0D3B;
L_0D3B:
    CHK(0x0D3Bu);
    z->t+=10; /* jp nz,$0D1A */
    if(!(z->f&ZF_Z)) goto L_0D1A;
    goto L_0D3E;
L_0D3E:
    CHK(0x0D3Eu);
    z->t+=23; /* set 6,(iy+0) */
    {uint16_t a_=(uint16_t)(z->iy+(0)); uint8_t r_=(uint8_t)(zt_z80_rd(z,a_)|(1u<<6)); zt_z80_wr(z,a_,r_); }
    goto L_0D42;
L_0D42:
    CHK(0x0D42u);
    z->t+=12; /* jr $0D1A */
    goto L_0D1A;
L_0D44:
    CHK(0x0D44u);
    z->t+=19; /* ld a,(ix+0) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(0))));
    goto L_0D47;
L_0D47:
    CHK(0x0D47u);
    z->t+=7; /* cp $FF */
    zt_z80_alu(z,7,0xFFu);
    goto L_0D49;
L_0D49:
    CHK(0x0D49u);
    z->t+=11; /* ret z */
    if((z->f&ZF_Z)){ z->pc=zt_z80_pop(z); goto dispatch; } z->t-=6;
    goto L_0D4A;
L_0D4A:
    CHK(0x0D4Au);
    z->t+=4; /* ld d,a */
    z->d=(uint8_t)(z->a);
    goto L_0D4B;
L_0D4B:
    CHK(0x0D4Bu);
    z->t+=7; /* ld b,$00 */
    z->b=(uint8_t)(0x00u);
    goto L_0D4D;
L_0D4D:
    CHK(0x0D4Du);
    z->t+=19; /* ld c,(ix+3) */
    z->c=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(3))));
    goto L_0D50;
L_0D50:
    CHK(0x0D50u);
    z->t+=8; /* sla c */
    z->c=(uint8_t)(zt_z80_rot(z,4,z->c));
    goto L_0D52;
L_0D52:
    CHK(0x0D52u);
    z->t+=8; /* sla c */
    z->c=(uint8_t)(zt_z80_rot(z,4,z->c));
    goto L_0D54;
L_0D54:
    CHK(0x0D54u);
    z->t+=8; /* sla c */
    z->c=(uint8_t)(zt_z80_rot(z,4,z->c));
    goto L_0D56;
L_0D56:
    CHK(0x0D56u);
    z->t+=8; /* sla c */
    z->c=(uint8_t)(zt_z80_rot(z,4,z->c));
    goto L_0D58;
L_0D58:
    CHK(0x0D58u);
    z->t+=8; /* sla c */
    z->c=(uint8_t)(zt_z80_rot(z,4,z->c));
    goto L_0D5A;
L_0D5A:
    CHK(0x0D5Au);
    z->t+=8; /* rl b */
    z->b=(uint8_t)(zt_z80_rot(z,2,z->b));
    goto L_0D5C;
L_0D5C:
    CHK(0x0D5Cu);
    z->t+=10; /* ld hl,$1B86 */
    {uint16_t v_=(uint16_t)(0x1B86u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0D5F;
L_0D5F:
    CHK(0x0D5Fu);
    z->t+=11; /* add hl,bc */
    {uint16_t v_=(uint16_t)(zt_z80_add16(z,HL,BC)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0D60;
L_0D60:
    CHK(0x0D60u);
    z->t+=12; /* bit 4,(hl) */
    zt_z80_bit(z,4,zt_z80_rd(z,HL));
    goto L_0D62;
L_0D62:
    CHK(0x0D62u);
    z->t+=10; /* jp nz,$0E06 */
    if(!(z->f&ZF_Z)) goto L_0E06;
    goto L_0D65;
L_0D65:
    CHK(0x0D65u);
    z->t+=4; /* ld a,d */
    z->a=(uint8_t)(z->d);
    goto L_0D66;
L_0D66:
    CHK(0x0D66u);
    z->t+=7; /* and $07 */
    zt_z80_alu(z,4,0x07u);
    goto L_0D68;
L_0D68:
    CHK(0x0D68u);
    z->t+=7; /* or $80 */
    zt_z80_alu(z,6,0x80u);
    goto L_0D6A;
L_0D6A:
    CHK(0x0D6Au);
    z->t+=19; /* ld (ix+0),a */
    zt_z80_wr(z,(uint16_t)(z->ix+(0)),z->a);
    goto L_0D6D;
L_0D6D:
    CHK(0x0D6Du);
    z->t+=19; /* ld (ix+4),$00 */
    zt_z80_wr(z,(uint16_t)(z->ix+(4)),0x00u);
    goto L_0D71;
L_0D71:
    CHK(0x0D71u);
    z->t+=19; /* ld (ix+5),$00 */
    zt_z80_wr(z,(uint16_t)(z->ix+(5)),0x00u);
    goto L_0D75;
L_0D75:
    CHK(0x0D75u);
    z->t+=19; /* ld (ix+6),$00 */
    zt_z80_wr(z,(uint16_t)(z->ix+(6)),0x00u);
    goto L_0D79;
L_0D79:
    CHK(0x0D79u);
    z->t+=7; /* and $07 */
    zt_z80_alu(z,4,0x07u);
    goto L_0D7B;
L_0D7B:
    CHK(0x0D7Bu);
    z->t+=13; /* ld ($0CFA),a */
    zt_z80_wr(z,0x0CFAu,z->a);
    goto L_0D7E;
L_0D7E:
    CHK(0x0D7Eu);
    z->t+=8; /* bit 0,e */
    zt_z80_bit(z,0,z->e);
    goto L_0D80;
L_0D80:
    CHK(0x0D80u);
    z->t+=10; /* jp nz,$0E0E */
    if(!(z->f&ZF_Z)) goto L_0E0E;
    goto L_0D83;
L_0D83:
    CHK(0x0D83u);
    z->t+=8; /* bit 5,d */
    zt_z80_bit(z,5,z->d);
    goto L_0D85;
L_0D85:
    CHK(0x0D85u);
    z->t+=12; /* jr z,$0D9A */
    if((z->f&ZF_Z)) goto L_0D9A;
    z->t-=5;
    goto L_0D87;
L_0D87:
    CHK(0x0D87u);
    z->t+=7; /* ld a,$C9 */
    z->a=(uint8_t)(0xC9u);
    goto L_0D89;
L_0D89:
    CHK(0x0D89u);
    z->t+=13; /* ld ($02B7),a */
    zt_z80_wr(z,0x02B7u,z->a);
    goto L_0D8C;
L_0D8C:
    CHK(0x0D8Cu);
    z->t+=13; /* ld ($0302),a */
    zt_z80_wr(z,0x0302u,z->a);
    goto L_0D8F;
L_0D8F:
    CHK(0x0D8Fu);
    z->t+=10; /* ld hl,$4000 */
    {uint16_t v_=(uint16_t)(0x4000u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0D92;
L_0D92:
    CHK(0x0D92u);
    z->t+=10; /* ld (hl),$2B */
    zt_z80_wr(z,HL,(uint8_t)(0x2Bu));
    goto L_0D94;
L_0D94:
    CHK(0x0D94u);
    z->t+=6; /* inc hl */
    {uint16_t v_=(uint16_t)(HL+1u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0D95;
L_0D95:
    CHK(0x0D95u);
    z->t+=10; /* ld (hl),$00 */
    zt_z80_wr(z,HL,(uint8_t)(0x00u));
    goto L_0D97;
L_0D97:
    CHK(0x0D97u);
    z->t+=10; /* jp $0E06 */
    goto L_0E06;
L_0D9A:
    CHK(0x0D9Au);
    z->t+=7; /* ld d,$00 */
    z->d=(uint8_t)(0x00u);
    goto L_0D9C;
L_0D9C:
    CHK(0x0D9Cu);
    z->t+=7; /* cp $03 */
    zt_z80_alu(z,7,0x03u);
    goto L_0D9E;
L_0D9E:
    CHK(0x0D9Eu);
    z->t+=12; /* jr c,$0DA4 */
    if((z->f&ZF_C)) goto L_0DA4;
    z->t-=5;
    goto L_0DA0;
L_0DA0:
    CHK(0x0DA0u);
    z->t+=7; /* sub $04 */
    zt_z80_alu(z,2,0x04u);
    goto L_0DA2;
L_0DA2:
    CHK(0x0DA2u);
    z->t+=7; /* ld d,$02 */
    z->d=(uint8_t)(0x02u);
    goto L_0DA4;
L_0DA4:
    CHK(0x0DA4u);
    z->t+=11; /* push de */
    zt_z80_push(z,DE);
    goto L_0DA5;
L_0DA5:
    CHK(0x0DA5u);
    z->t+=4; /* ld e,a */
    z->e=(uint8_t)(z->a);
    goto L_0DA6;
L_0DA6:
    CHK(0x0DA6u);
    z->t+=7; /* ld h,$40 */
    z->h=(uint8_t)(0x40u);
    goto L_0DA8;
L_0DA8:
    CHK(0x0DA8u);
    z->t+=7; /* ld l,$00 */
    z->l=(uint8_t)(0x00u);
    goto L_0DAA;
L_0DAA:
    CHK(0x0DAAu);
    z->t+=7; /* ld a,$40 */
    z->a=(uint8_t)(0x40u);
    goto L_0DAC;
L_0DAC:
    CHK(0x0DACu);
    z->t+=4; /* add a,e */
    zt_z80_alu(z,0,z->e);
    goto L_0DAD;
L_0DAD:
    CHK(0x0DADu);
    z->t+=4; /* ld b,a */
    z->b=(uint8_t)(z->a);
    goto L_0DAE;
L_0DAE:
    CHK(0x0DAEu);
    z->t+=7; /* ld c,$7F */
    z->c=(uint8_t)(0x7Fu);
    goto L_0DB0;
L_0DB0:
    CHK(0x0DB0u);
    z->t+=7; /* ld a,$80 */
    z->a=(uint8_t)(0x80u);
    goto L_0DB2;
L_0DB2:
    CHK(0x0DB2u);
    z->t+=7; /* and (hl) */
    zt_z80_alu(z,4,zt_z80_rd(z,HL));
    goto L_0DB3;
L_0DB3:
    CHK(0x0DB3u);
    z->t+=10; /* jp m,$0DB2 */
    if((z->f&ZF_S)) goto L_0DB2;
    goto L_0DB6;
L_0DB6:
    CHK(0x0DB6u);
    z->t+=4; /* ld l,d */
    z->l=(uint8_t)(z->d);
    goto L_0DB7;
L_0DB7:
    CHK(0x0DB7u);
    z->t+=7; /* ld (hl),b */
    zt_z80_wr(z,HL,(uint8_t)(z->b));
    goto L_0DB8;
L_0DB8:
    CHK(0x0DB8u);
    z->t+=4; /* inc l */
    z->l=(uint8_t)(zt_z80_inc8(z,z->l));
    goto L_0DB9;
L_0DB9:
    CHK(0x0DB9u);
    z->t+=7; /* ld (hl),c */
    zt_z80_wr(z,HL,(uint8_t)(z->c));
    goto L_0DBA;
L_0DBA:
    CHK(0x0DBAu);
    z->t+=7; /* ld l,$00 */
    z->l=(uint8_t)(0x00u);
    goto L_0DBC;
L_0DBC:
    CHK(0x0DBCu);
    z->t+=7; /* ld a,$44 */
    z->a=(uint8_t)(0x44u);
    goto L_0DBE;
L_0DBE:
    CHK(0x0DBEu);
    z->t+=4; /* add a,e */
    zt_z80_alu(z,0,z->e);
    goto L_0DBF;
L_0DBF:
    CHK(0x0DBFu);
    z->t+=4; /* ld b,a */
    z->b=(uint8_t)(z->a);
    goto L_0DC0;
L_0DC0:
    CHK(0x0DC0u);
    z->t+=7; /* ld c,$7F */
    z->c=(uint8_t)(0x7Fu);
    goto L_0DC2;
L_0DC2:
    CHK(0x0DC2u);
    z->t+=7; /* ld a,$80 */
    z->a=(uint8_t)(0x80u);
    goto L_0DC4;
L_0DC4:
    CHK(0x0DC4u);
    z->t+=7; /* and (hl) */
    zt_z80_alu(z,4,zt_z80_rd(z,HL));
    goto L_0DC5;
L_0DC5:
    CHK(0x0DC5u);
    z->t+=10; /* jp m,$0DC4 */
    if((z->f&ZF_S)) goto L_0DC4;
    goto L_0DC8;
L_0DC8:
    CHK(0x0DC8u);
    z->t+=4; /* ld l,d */
    z->l=(uint8_t)(z->d);
    goto L_0DC9;
L_0DC9:
    CHK(0x0DC9u);
    z->t+=7; /* ld (hl),b */
    zt_z80_wr(z,HL,(uint8_t)(z->b));
    goto L_0DCA;
L_0DCA:
    CHK(0x0DCAu);
    z->t+=4; /* inc l */
    z->l=(uint8_t)(zt_z80_inc8(z,z->l));
    goto L_0DCB;
L_0DCB:
    CHK(0x0DCBu);
    z->t+=7; /* ld (hl),c */
    zt_z80_wr(z,HL,(uint8_t)(z->c));
    goto L_0DCC;
L_0DCC:
    CHK(0x0DCCu);
    z->t+=7; /* ld l,$00 */
    z->l=(uint8_t)(0x00u);
    goto L_0DCE;
L_0DCE:
    CHK(0x0DCEu);
    z->t+=7; /* ld a,$48 */
    z->a=(uint8_t)(0x48u);
    goto L_0DD0;
L_0DD0:
    CHK(0x0DD0u);
    z->t+=4; /* add a,e */
    zt_z80_alu(z,0,z->e);
    goto L_0DD1;
L_0DD1:
    CHK(0x0DD1u);
    z->t+=4; /* ld b,a */
    z->b=(uint8_t)(z->a);
    goto L_0DD2;
L_0DD2:
    CHK(0x0DD2u);
    z->t+=7; /* ld c,$7F */
    z->c=(uint8_t)(0x7Fu);
    goto L_0DD4;
L_0DD4:
    CHK(0x0DD4u);
    z->t+=7; /* ld a,$80 */
    z->a=(uint8_t)(0x80u);
    goto L_0DD6;
L_0DD6:
    CHK(0x0DD6u);
    z->t+=7; /* and (hl) */
    zt_z80_alu(z,4,zt_z80_rd(z,HL));
    goto L_0DD7;
L_0DD7:
    CHK(0x0DD7u);
    z->t+=10; /* jp m,$0DD6 */
    if((z->f&ZF_S)) goto L_0DD6;
    goto L_0DDA;
L_0DDA:
    CHK(0x0DDAu);
    z->t+=4; /* ld l,d */
    z->l=(uint8_t)(z->d);
    goto L_0DDB;
L_0DDB:
    CHK(0x0DDBu);
    z->t+=7; /* ld (hl),b */
    zt_z80_wr(z,HL,(uint8_t)(z->b));
    goto L_0DDC;
L_0DDC:
    CHK(0x0DDCu);
    z->t+=4; /* inc l */
    z->l=(uint8_t)(zt_z80_inc8(z,z->l));
    goto L_0DDD;
L_0DDD:
    CHK(0x0DDDu);
    z->t+=7; /* ld (hl),c */
    zt_z80_wr(z,HL,(uint8_t)(z->c));
    goto L_0DDE;
L_0DDE:
    CHK(0x0DDEu);
    z->t+=7; /* ld l,$00 */
    z->l=(uint8_t)(0x00u);
    goto L_0DE0;
L_0DE0:
    CHK(0x0DE0u);
    z->t+=7; /* ld a,$4C */
    z->a=(uint8_t)(0x4Cu);
    goto L_0DE2;
L_0DE2:
    CHK(0x0DE2u);
    z->t+=4; /* add a,e */
    zt_z80_alu(z,0,z->e);
    goto L_0DE3;
L_0DE3:
    CHK(0x0DE3u);
    z->t+=4; /* ld b,a */
    z->b=(uint8_t)(z->a);
    goto L_0DE4;
L_0DE4:
    CHK(0x0DE4u);
    z->t+=7; /* ld c,$7F */
    z->c=(uint8_t)(0x7Fu);
    goto L_0DE6;
L_0DE6:
    CHK(0x0DE6u);
    z->t+=7; /* ld a,$80 */
    z->a=(uint8_t)(0x80u);
    goto L_0DE8;
L_0DE8:
    CHK(0x0DE8u);
    z->t+=7; /* and (hl) */
    zt_z80_alu(z,4,zt_z80_rd(z,HL));
    goto L_0DE9;
L_0DE9:
    CHK(0x0DE9u);
    z->t+=10; /* jp m,$0DE8 */
    if((z->f&ZF_S)) goto L_0DE8;
    goto L_0DEC;
L_0DEC:
    CHK(0x0DECu);
    z->t+=4; /* ld l,d */
    z->l=(uint8_t)(z->d);
    goto L_0DED;
L_0DED:
    CHK(0x0DEDu);
    z->t+=7; /* ld (hl),b */
    zt_z80_wr(z,HL,(uint8_t)(z->b));
    goto L_0DEE;
L_0DEE:
    CHK(0x0DEEu);
    z->t+=4; /* inc l */
    z->l=(uint8_t)(zt_z80_inc8(z,z->l));
    goto L_0DEF;
L_0DEF:
    CHK(0x0DEFu);
    z->t+=7; /* ld (hl),c */
    zt_z80_wr(z,HL,(uint8_t)(z->c));
    goto L_0DF0;
L_0DF0:
    CHK(0x0DF0u);
    z->t+=10; /* pop de */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_0DF1;
L_0DF1:
    CHK(0x0DF1u);
    z->t+=13; /* ld a,($0CFA) */
    z->a=zt_z80_rd(z,0x0CFAu);
    goto L_0DF4;
L_0DF4:
    CHK(0x0DF4u);
    z->t+=14; /* ld iy,$4000 */
    z->iy=(uint16_t)(0x4000u);
    goto L_0DF8;
L_0DF8:
    CHK(0x0DF8u);
    z->t+=4; /* ld a,a */
    z->a=(uint8_t)(z->a);
    goto L_0DF9;
L_0DF9:
    CHK(0x0DF9u);
    z->t+=20; /* bit 7,(iy+0) */
    zt_z80_bit(z,7,zt_z80_rd(z,(uint16_t)(z->iy+(0))));
    goto L_0DFD;
L_0DFD:
    CHK(0x0DFDu);
    z->t+=12; /* jr nz,$0DF9 */
    if(!(z->f&ZF_Z)) goto L_0DF9;
    z->t-=5;
    goto L_0DFF;
L_0DFF:
    CHK(0x0DFFu);
    z->t+=19; /* ld (iy+0),$28 */
    zt_z80_wr(z,(uint16_t)(z->iy+(0)),0x28u);
    goto L_0E03;
L_0E03:
    CHK(0x0E03u);
    z->t+=19; /* ld (iy+1),a */
    zt_z80_wr(z,(uint16_t)(z->iy+(1)),z->a);
    goto L_0E06;
L_0E06:
    CHK(0x0E06u);
    z->t+=10; /* ld bc,$0007 */
    {uint16_t v_=(uint16_t)(0x0007u); z->b=(uint8_t)(v_>>8); z->c=(uint8_t)v_;}
    goto L_0E09;
L_0E09:
    CHK(0x0E09u);
    z->t+=15; /* add ix,bc */
    z->ix=(uint16_t)(zt_z80_add16(z,z->ix,BC));
    goto L_0E0B;
L_0E0B:
    CHK(0x0E0Bu);
    z->t+=10; /* jp $0D44 */
    goto L_0D44;
L_0E0E:
    CHK(0x0E0Eu);
    z->t+=14; /* ld iy,$0009 */
    z->iy=(uint16_t)(0x0009u);
    goto L_0E12;
L_0E12:
    CHK(0x0E12u);
    z->t+=4; /* ld c,a */
    z->c=(uint8_t)(z->a);
    goto L_0E13;
L_0E13:
    CHK(0x0E13u);
    z->t+=7; /* ld b,$00 */
    z->b=(uint8_t)(0x00u);
    goto L_0E15;
L_0E15:
    CHK(0x0E15u);
    z->t+=15; /* add iy,bc */
    z->iy=(uint16_t)(zt_z80_add16(z,z->iy,BC));
    goto L_0E17;
L_0E17:
    CHK(0x0E17u);
    z->t+=19; /* ld (iy+0),$04 */
    zt_z80_wr(z,(uint16_t)(z->iy+(0)),0x04u);
    goto L_0E1B;
L_0E1B:
    CHK(0x0E1Bu);
    z->t+=12; /* jr $0E06 */
    goto L_0E06;
L_0E1D:
    CHK(0x0E1Du);
    z->t+=10; /* ld de,$00DA */
    {uint16_t v_=(uint16_t)(0x00DAu); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_0E20;
L_0E20:
    CHK(0x0E20u);
    z->t+=17; /* call $115B */
    zt_z80_push(z,0x0E23u); goto L_115B;
L_0E23:
    CHK(0x0E23u);
    z->t+=4; /* xor a */
    zt_z80_alu(z,5,z->a);
    goto L_0E24;
L_0E24:
    CHK(0x0E24u);
    z->t+=8; /* sla l */
    z->l=(uint8_t)(zt_z80_rot(z,4,z->l));
    goto L_0E26;
L_0E26:
    CHK(0x0E26u);
    z->t+=8; /* rl h */
    z->h=(uint8_t)(zt_z80_rot(z,2,z->h));
    goto L_0E28;
L_0E28:
    CHK(0x0E28u);
    z->t+=4; /* rla */
    {unsigned c_=z->a>>7; z->a=(uint8_t)((z->a<<1)|(z->f&ZF_C)); z->f=(uint8_t)((z->f&(ZF_S|ZF_Z|ZF_P))|(z->a&(ZF_X|ZF_Y))|c_);}
    goto L_0E29;
L_0E29:
    CHK(0x0E29u);
    z->t+=4; /* ld l,h */
    z->l=(uint8_t)(z->h);
    goto L_0E2A;
L_0E2A:
    CHK(0x0E2Au);
    z->t+=4; /* ld h,a */
    z->h=(uint8_t)(z->a);
    goto L_0E2B;
L_0E2B:
    CHK(0x0E2Bu);
    z->t+=16; /* ld ($08BE),hl */
    zt_z80_wr16(z,0x08BEu,HL);
    goto L_0E2E;
L_0E2E:
    CHK(0x0E2Eu);
    z->t+=10; /* ret */
    z->pc=zt_z80_pop(z); goto dispatch;
L_0E2F:
    CHK(0x0E2Fu);
    z->t+=19; /* ld b,(ix+6) */
    z->b=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(6))));
    goto L_0E32;
L_0E32:
    CHK(0x0E32u);
    z->t+=7; /* ld d,$00 */
    z->d=(uint8_t)(0x00u);
    goto L_0E34;
L_0E34:
    CHK(0x0E34u);
    z->t+=14; /* ld iy,$0F78 */
    z->iy=(uint16_t)(0x0F78u);
    goto L_0E38;
L_0E38:
    CHK(0x0E38u);
    z->t+=15; /* add iy,de */
    z->iy=(uint16_t)(zt_z80_add16(z,z->iy,DE));
    goto L_0E3A;
L_0E3A:
    CHK(0x0E3Au);
    z->t+=14; /* ld ix,$0EAD */
    z->ix=(uint16_t)(0x0EADu);
    goto L_0E3E;
L_0E3E:
    CHK(0x0E3Eu);
    z->t+=19; /* ld a,(ix+0) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(0))));
    goto L_0E41;
L_0E41:
    CHK(0x0E41u);
    z->t+=8; /* bit 7,a */
    zt_z80_bit(z,7,z->a);
    goto L_0E43;
L_0E43:
    CHK(0x0E43u);
    z->t+=12; /* jr nz,$0E4C */
    if(!(z->f&ZF_Z)) goto L_0E4C;
    z->t-=5;
    goto L_0E45;
L_0E45:
    CHK(0x0E45u);
    z->t+=4; /* cp e */
    zt_z80_alu(z,7,z->e);
    goto L_0E46;
L_0E46:
    CHK(0x0E46u);
    z->t+=12; /* jr z,$0E5E */
    if((z->f&ZF_Z)) goto L_0E5E;
    z->t-=5;
    goto L_0E48;
L_0E48:
    CHK(0x0E48u);
    z->t+=10; /* inc ix */
    z->ix=(uint16_t)(z->ix+1u);
    goto L_0E4A;
L_0E4A:
    CHK(0x0E4Au);
    z->t+=12; /* jr $0E3E */
    goto L_0E3E;
L_0E4C:
    CHK(0x0E4Cu);
    z->t+=14; /* ld ix,$0EAD */
    z->ix=(uint16_t)(0x0EADu);
    goto L_0E50;
L_0E50:
    CHK(0x0E50u);
    z->t+=19; /* ld a,(ix+0) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(0))));
    goto L_0E53;
L_0E53:
    CHK(0x0E53u);
    z->t+=8; /* bit 7,a */
    zt_z80_bit(z,7,z->a);
    goto L_0E55;
L_0E55:
    CHK(0x0E55u);
    z->t+=11; /* ret nz */
    if(!(z->f&ZF_Z)){ z->pc=zt_z80_pop(z); goto dispatch; } z->t-=6;
    goto L_0E56;
L_0E56:
    CHK(0x0E56u);
    z->t+=8; /* bit 6,a */
    zt_z80_bit(z,6,z->a);
    goto L_0E58;
L_0E58:
    CHK(0x0E58u);
    z->t+=12; /* jr nz,$0E5E */
    if(!(z->f&ZF_Z)) goto L_0E5E;
    z->t-=5;
    goto L_0E5A;
L_0E5A:
    CHK(0x0E5Au);
    z->t+=10; /* inc ix */
    z->ix=(uint16_t)(z->ix+1u);
    goto L_0E5C;
L_0E5C:
    CHK(0x0E5Cu);
    z->t+=12; /* jr $0E50 */
    goto L_0E50;
L_0E5E:
    CHK(0x0E5Eu);
    z->t+=8; /* bit 3,b */
    zt_z80_bit(z,3,z->b);
    goto L_0E60;
L_0E60:
    CHK(0x0E60u);
    z->t+=12; /* jr z,$0E64 */
    if((z->f&ZF_Z)) goto L_0E64;
    z->t-=5;
    goto L_0E62;
L_0E62:
    CHK(0x0E62u);
    z->t+=8; /* set 5,e */
    z->e=(uint8_t)(z->e|(1u<<5));
    goto L_0E64;
L_0E64:
    CHK(0x0E64u);
    z->t+=19; /* ld (ix+0),e */
    zt_z80_wr(z,(uint16_t)(z->ix+(0)),z->e);
    goto L_0E67;
L_0E67:
    CHK(0x0E67u);
    z->t+=19; /* ld (ix+13),$00 */
    zt_z80_wr(z,(uint16_t)(z->ix+(13)),0x00u);
    goto L_0E6B;
L_0E6B:
    CHK(0x0E6Bu);
    z->t+=7; /* ld b,$00 */
    z->b=(uint8_t)(0x00u);
    goto L_0E6D;
L_0E6D:
    CHK(0x0E6Du);
    z->t+=8; /* sla c */
    z->c=(uint8_t)(zt_z80_rot(z,4,z->c));
    goto L_0E6F;
L_0E6F:
    CHK(0x0E6Fu);
    z->t+=16; /* ld hl,($0AA8) */
    {uint16_t v_=(uint16_t)(zt_z80_rd16(z,0x0AA8u)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0E72;
L_0E72:
    CHK(0x0E72u);
    z->t+=13; /* ld a,($0AAA) */
    z->a=zt_z80_rd(z,0x0AAAu);
    goto L_0E75;
L_0E75:
    CHK(0x0E75u);
    z->t+=11; /* add hl,bc */
    {uint16_t v_=(uint16_t)(zt_z80_add16(z,HL,BC)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0E76;
L_0E76:
    CHK(0x0E76u);
    z->t+=7; /* adc a,$00 */
    zt_z80_alu(z,1,0x00u);
    goto L_0E78;
L_0E78:
    CHK(0x0E78u);
    z->t+=7; /* ld c,$02 */
    z->c=(uint8_t)(0x02u);
    goto L_0E7A;
L_0E7A:
    CHK(0x0E7Au);
    z->t+=10; /* ld de,$1728 */
    {uint16_t v_=(uint16_t)(0x1728u); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_0E7D;
L_0E7D:
    CHK(0x0E7Du);
    z->t+=17; /* call $01F9 */
    zt_z80_push(z,0x0E80u); goto L_01F9;
L_0E80:
    CHK(0x0E80u);
    z->t+=20; /* ld de,($1728) */
    {uint16_t v_=(uint16_t)(zt_z80_rd16(z,0x1728u)); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_0E84;
L_0E84:
    CHK(0x0E84u);
    z->t+=16; /* ld hl,($0AA8) */
    {uint16_t v_=(uint16_t)(zt_z80_rd16(z,0x0AA8u)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0E87;
L_0E87:
    CHK(0x0E87u);
    z->t+=13; /* ld a,($0AAA) */
    z->a=zt_z80_rd(z,0x0AAAu);
    goto L_0E8A;
L_0E8A:
    CHK(0x0E8Au);
    z->t+=11; /* add hl,de */
    {uint16_t v_=(uint16_t)(zt_z80_add16(z,HL,DE)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0E8B;
L_0E8B:
    CHK(0x0E8Bu);
    z->t+=7; /* adc a,$00 */
    zt_z80_alu(z,1,0x00u);
    goto L_0E8D;
L_0E8D:
    CHK(0x0E8Du);
    z->t+=7; /* ld c,$20 */
    z->c=(uint8_t)(0x20u);
    goto L_0E8F;
L_0E8F:
    CHK(0x0E8Fu);
    z->t+=7; /* ld d,$1E */
    z->d=(uint8_t)(0x1Eu);
    goto L_0E91;
L_0E91:
    CHK(0x0E91u);
    z->t+=19; /* ld e,(ix+25) */
    z->e=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(25))));
    goto L_0E94;
L_0E94:
    CHK(0x0E94u);
    z->t+=17; /* call $01F9 */
    zt_z80_push(z,0x0E97u); goto L_01F9;
L_0E97:
    CHK(0x0E97u);
    z->t+=7; /* ld d,$1E */
    z->d=(uint8_t)(0x1Eu);
    goto L_0E99;
L_0E99:
    CHK(0x0E99u);
    z->t+=19; /* ld e,(ix+25) */
    z->e=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(25))));
    goto L_0E9C;
L_0E9C:
    CHK(0x0E9Cu);
    z->t+=7; /* ld a,(de) */
    z->a=zt_z80_rd(z,DE);
    goto L_0E9D;
L_0E9D:
    CHK(0x0E9Du);
    z->t+=19; /* ld (iy+32),a */
    zt_z80_wr(z,(uint16_t)(z->iy+(32)),z->a);
    goto L_0EA0;
L_0EA0:
    CHK(0x0EA0u);
    z->t+=6; /* inc de */
    {uint16_t v_=(uint16_t)(DE+1u); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_0EA1;
L_0EA1:
    CHK(0x0EA1u);
    z->t+=7; /* ld a,(de) */
    z->a=zt_z80_rd(z,DE);
    goto L_0EA2;
L_0EA2:
    CHK(0x0EA2u);
    z->t+=19; /* ld (iy+48),a */
    zt_z80_wr(z,(uint16_t)(z->iy+(48)),z->a);
    goto L_0EA5;
L_0EA5:
    CHK(0x0EA5u);
    z->t+=6; /* inc de */
    {uint16_t v_=(uint16_t)(DE+1u); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_0EA6;
L_0EA6:
    CHK(0x0EA6u);
    z->t+=19; /* ld (ix+5),e */
    zt_z80_wr(z,(uint16_t)(z->ix+(5)),z->e);
    goto L_0EA9;
L_0EA9:
    CHK(0x0EA9u);
    z->t+=19; /* ld (ix+9),d */
    zt_z80_wr(z,(uint16_t)(z->ix+(9)),z->d);
    goto L_0EAC;
L_0EAC:
    CHK(0x0EACu);
    z->t+=10; /* ret */
    z->pc=zt_z80_pop(z); goto dispatch;
L_0ECA:
    CHK(0x0ECAu);
    z->t+=14; /* ld ix,$0EAD */
    z->ix=(uint16_t)(0x0EADu);
    goto L_0ECE;
L_0ECE:
    CHK(0x0ECEu);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x0ED1u); goto L_02B7;
L_0ED1:
    CHK(0x0ED1u);
    z->t+=19; /* ld c,(ix+0) */
    z->c=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(0))));
    goto L_0ED4;
L_0ED4:
    CHK(0x0ED4u);
    z->t+=8; /* bit 7,c */
    zt_z80_bit(z,7,z->c);
    goto L_0ED6;
L_0ED6:
    CHK(0x0ED6u);
    z->t+=11; /* ret nz */
    if(!(z->f&ZF_Z)){ z->pc=zt_z80_pop(z); goto dispatch; } z->t-=6;
    goto L_0ED7;
L_0ED7:
    CHK(0x0ED7u);
    z->t+=8; /* bit 6,c */
    zt_z80_bit(z,6,z->c);
    goto L_0ED9;
L_0ED9:
    CHK(0x0ED9u);
    z->t+=12; /* jr z,$0EDF */
    if((z->f&ZF_Z)) goto L_0EDF;
    z->t-=5;
    goto L_0EDB;
L_0EDB:
    CHK(0x0EDBu);
    z->t+=10; /* inc ix */
    z->ix=(uint16_t)(z->ix+1u);
    goto L_0EDD;
L_0EDD:
    CHK(0x0EDDu);
    z->t+=12; /* jr $0ECE */
    goto L_0ECE;
L_0EDF:
    CHK(0x0EDFu);
    z->t+=13; /* ld a,($08C2) */
    z->a=zt_z80_rd(z,0x08C2u);
    goto L_0EE2;
L_0EE2:
    CHK(0x0EE2u);
    z->t+=8; /* bit 5,c */
    zt_z80_bit(z,5,z->c);
    goto L_0EE4;
L_0EE4:
    CHK(0x0EE4u);
    z->t+=12; /* jr nz,$0EEC */
    if(!(z->f&ZF_Z)) goto L_0EEC;
    z->t-=5;
    goto L_0EE6;
L_0EE6:
    CHK(0x0EE6u);
    z->t+=8; /* bit 1,a */
    zt_z80_bit(z,1,z->a);
    goto L_0EE8;
L_0EE8:
    CHK(0x0EE8u);
    z->t+=12; /* jr nz,$0EF0 */
    if(!(z->f&ZF_Z)) goto L_0EF0;
    z->t-=5;
    goto L_0EEA;
L_0EEA:
    CHK(0x0EEAu);
    z->t+=12; /* jr $0EDB */
    goto L_0EDB;
L_0EEC:
    CHK(0x0EECu);
    z->t+=8; /* bit 0,a */
    zt_z80_bit(z,0,z->a);
    goto L_0EEE;
L_0EEE:
    CHK(0x0EEEu);
    z->t+=12; /* jr z,$0EDB */
    if((z->f&ZF_Z)) goto L_0EDB;
    z->t-=5;
    goto L_0EF0;
L_0EF0:
    CHK(0x0EF0u);
    z->t+=19; /* ld a,(ix+13) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(13))));
    goto L_0EF3;
L_0EF3:
    CHK(0x0EF3u);
    z->t+=7; /* sub $01 */
    zt_z80_alu(z,2,0x01u);
    goto L_0EF5;
L_0EF5:
    CHK(0x0EF5u);
    z->t+=12; /* jr nc,$0F16 */
    if(!(z->f&ZF_C)) goto L_0F16;
    z->t-=5;
    goto L_0EF7;
L_0EF7:
    CHK(0x0EF7u);
    z->t+=19; /* ld l,(ix+5) */
    z->l=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(5))));
    goto L_0EFA;
L_0EFA:
    CHK(0x0EFAu);
    z->t+=19; /* ld h,(ix+9) */
    z->h=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(9))));
    goto L_0EFD;
L_0EFD:
    CHK(0x0EFDu);
    z->t+=7; /* ld a,(hl) */
    z->a=(uint8_t)(zt_z80_rd(z,HL));
    goto L_0EFE;
L_0EFE:
    CHK(0x0EFEu);
    z->t+=7; /* sub $01 */
    zt_z80_alu(z,2,0x01u);
    goto L_0F00;
L_0F00:
    CHK(0x0F00u);
    z->t+=12; /* jr c,$0F40 */
    if((z->f&ZF_C)) goto L_0F40;
    z->t-=5;
    goto L_0F02;
L_0F02:
    CHK(0x0F02u);
    z->t+=6; /* inc hl */
    {uint16_t v_=(uint16_t)(HL+1u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0F03;
L_0F03:
    CHK(0x0F03u);
    z->t+=7; /* ld b,(hl) */
    z->b=(uint8_t)(zt_z80_rd(z,HL));
    goto L_0F04;
L_0F04:
    CHK(0x0F04u);
    z->t+=19; /* ld (ix+17),b */
    zt_z80_wr(z,(uint16_t)(z->ix+(17)),z->b);
    goto L_0F07;
L_0F07:
    CHK(0x0F07u);
    z->t+=6; /* inc hl */
    {uint16_t v_=(uint16_t)(HL+1u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0F08;
L_0F08:
    CHK(0x0F08u);
    z->t+=7; /* ld b,(hl) */
    z->b=(uint8_t)(zt_z80_rd(z,HL));
    goto L_0F09;
L_0F09:
    CHK(0x0F09u);
    z->t+=19; /* ld (ix+21),b */
    zt_z80_wr(z,(uint16_t)(z->ix+(21)),z->b);
    goto L_0F0C;
L_0F0C:
    CHK(0x0F0Cu);
    z->t+=6; /* inc hl */
    {uint16_t v_=(uint16_t)(HL+1u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0F0D;
L_0F0D:
    CHK(0x0F0Du);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x0F10u); goto L_02B7;
L_0F10:
    CHK(0x0F10u);
    z->t+=19; /* ld (ix+5),l */
    zt_z80_wr(z,(uint16_t)(z->ix+(5)),z->l);
    goto L_0F13;
L_0F13:
    CHK(0x0F13u);
    z->t+=19; /* ld (ix+9),h */
    zt_z80_wr(z,(uint16_t)(z->ix+(9)),z->h);
    goto L_0F16;
L_0F16:
    CHK(0x0F16u);
    z->t+=14; /* ld iy,$0F78 */
    z->iy=(uint16_t)(0x0F78u);
    goto L_0F1A;
L_0F1A:
    CHK(0x0F1Au);
    z->t+=7; /* ld b,$00 */
    z->b=(uint8_t)(0x00u);
    goto L_0F1C;
L_0F1C:
    CHK(0x0F1Cu);
    z->t+=8; /* res 5,c */
    z->c=(uint8_t)(z->c&(uint8_t)~(1u<<5));
    goto L_0F1E;
L_0F1E:
    CHK(0x0F1Eu);
    z->t+=15; /* add iy,bc */
    z->iy=(uint16_t)(zt_z80_add16(z,z->iy,BC));
    goto L_0F20;
L_0F20:
    CHK(0x0F20u);
    z->t+=19; /* ld (ix+13),a */
    zt_z80_wr(z,(uint16_t)(z->ix+(13)),z->a);
    goto L_0F23;
L_0F23:
    CHK(0x0F23u);
    z->t+=19; /* ld a,(iy+32) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->iy+(32))));
    goto L_0F26;
L_0F26:
    CHK(0x0F26u);
    z->t+=19; /* add a,(ix+17) */
    zt_z80_alu(z,0,zt_z80_rd(z,(uint16_t)(z->ix+(17))));
    goto L_0F29;
L_0F29:
    CHK(0x0F29u);
    z->t+=19; /* ld (iy+32),a */
    zt_z80_wr(z,(uint16_t)(z->iy+(32)),z->a);
    goto L_0F2C;
L_0F2C:
    CHK(0x0F2Cu);
    z->t+=19; /* ld a,(iy+48) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->iy+(48))));
    goto L_0F2F;
L_0F2F:
    CHK(0x0F2Fu);
    z->t+=19; /* adc a,(ix+21) */
    zt_z80_alu(z,1,zt_z80_rd(z,(uint16_t)(z->ix+(21))));
    goto L_0F32;
L_0F32:
    CHK(0x0F32u);
    z->t+=19; /* ld (iy+48),a */
    zt_z80_wr(z,(uint16_t)(z->iy+(48)),z->a);
    goto L_0F35;
L_0F35:
    CHK(0x0F35u);
    z->t+=23; /* set 0,(iy+64) */
    {uint16_t a_=(uint16_t)(z->iy+(64)); uint8_t r_=(uint8_t)(zt_z80_rd(z,a_)|(1u<<0)); zt_z80_wr(z,a_,r_); }
    goto L_0F39;
L_0F39:
    CHK(0x0F39u);
    z->t+=7; /* ld a,$01 */
    z->a=(uint8_t)(0x01u);
    goto L_0F3B;
L_0F3B:
    CHK(0x0F3Bu);
    z->t+=13; /* ld ($0F77),a */
    zt_z80_wr(z,0x0F77u,z->a);
    goto L_0F3E;
L_0F3E:
    CHK(0x0F3Eu);
    z->t+=12; /* jr $0EDB */
    goto L_0EDB;
L_0F40:
    CHK(0x0F40u);
    z->t+=14; /* ld iy,$0F78 */
    z->iy=(uint16_t)(0x0F78u);
    goto L_0F44;
L_0F44:
    CHK(0x0F44u);
    z->t+=7; /* ld b,$00 */
    z->b=(uint8_t)(0x00u);
    goto L_0F46;
L_0F46:
    CHK(0x0F46u);
    z->t+=8; /* res 5,c */
    z->c=(uint8_t)(z->c&(uint8_t)~(1u<<5));
    goto L_0F48;
L_0F48:
    CHK(0x0F48u);
    z->t+=15; /* add iy,bc */
    z->iy=(uint16_t)(zt_z80_add16(z,z->iy,BC));
    goto L_0F4A;
L_0F4A:
    CHK(0x0F4Au);
    z->t+=19; /* ld (iy+32),$00 */
    zt_z80_wr(z,(uint16_t)(z->iy+(32)),0x00u);
    goto L_0F4E;
L_0F4E:
    CHK(0x0F4Eu);
    z->t+=19; /* ld (iy+48),$00 */
    zt_z80_wr(z,(uint16_t)(z->iy+(48)),0x00u);
    goto L_0F52;
L_0F52:
    CHK(0x0F52u);
    z->t+=19; /* ld (ix+0),$40 */
    zt_z80_wr(z,(uint16_t)(z->ix+(0)),0x40u);
    goto L_0F56;
L_0F56:
    CHK(0x0F56u);
    z->t+=12; /* jr $0F35 */
    goto L_0F35;
L_0F58:
    CHK(0x0F58u);
    z->t+=4; /* ld c,a */
    z->c=(uint8_t)(z->a);
    goto L_0F59;
L_0F59:
    CHK(0x0F59u);
    z->t+=7; /* ld b,$00 */
    z->b=(uint8_t)(0x00u);
    goto L_0F5B;
L_0F5B:
    CHK(0x0F5Bu);
    z->t+=14; /* ld ix,$0F78 */
    z->ix=(uint16_t)(0x0F78u);
    goto L_0F5F;
L_0F5F:
    CHK(0x0F5Fu);
    z->t+=15; /* add ix,bc */
    z->ix=(uint16_t)(zt_z80_add16(z,z->ix,BC));
    goto L_0F61;
L_0F61:
    CHK(0x0F61u);
    z->t+=17; /* call $01D1 */
    zt_z80_push(z,0x0F64u); goto L_01D1;
L_0F64:
    CHK(0x0F64u);
    z->t+=19; /* ld (ix+0),a */
    zt_z80_wr(z,(uint16_t)(z->ix+(0)),z->a);
    goto L_0F67;
L_0F67:
    CHK(0x0F67u);
    z->t+=17; /* call $01D1 */
    zt_z80_push(z,0x0F6Au); goto L_01D1;
L_0F6A:
    CHK(0x0F6Au);
    z->t+=19; /* ld (ix+16),a */
    zt_z80_wr(z,(uint16_t)(z->ix+(16)),z->a);
    goto L_0F6D;
L_0F6D:
    CHK(0x0F6Du);
    z->t+=23; /* set 0,(ix+64) */
    {uint16_t a_=(uint16_t)(z->ix+(64)); uint8_t r_=(uint8_t)(zt_z80_rd(z,a_)|(1u<<0)); zt_z80_wr(z,a_,r_); }
    goto L_0F71;
L_0F71:
    CHK(0x0F71u);
    z->t+=7; /* ld a,$01 */
    z->a=(uint8_t)(0x01u);
    goto L_0F73;
L_0F73:
    CHK(0x0F73u);
    z->t+=13; /* ld ($0F77),a */
    zt_z80_wr(z,0x0F77u,z->a);
    goto L_0F76;
L_0F76:
    CHK(0x0F76u);
    z->t+=10; /* ret */
    z->pc=zt_z80_pop(z); goto dispatch;
L_0FC8:
    CHK(0x0FC8u);
    z->t+=13; /* ld a,($0F77) */
    z->a=zt_z80_rd(z,0x0F77u);
    goto L_0FCB;
L_0FCB:
    CHK(0x0FCBu);
    z->t+=4; /* or a */
    zt_z80_alu(z,6,z->a);
    goto L_0FCC;
L_0FCC:
    CHK(0x0FCCu);
    z->t+=11; /* ret z */
    if((z->f&ZF_Z)){ z->pc=zt_z80_pop(z); goto dispatch; } z->t-=6;
    goto L_0FCD;
L_0FCD:
    CHK(0x0FCDu);
    z->t+=4; /* xor a */
    zt_z80_alu(z,5,z->a);
    goto L_0FCE;
L_0FCE:
    CHK(0x0FCEu);
    z->t+=13; /* ld ($0F77),a */
    zt_z80_wr(z,0x0F77u,z->a);
    goto L_0FD1;
L_0FD1:
    CHK(0x0FD1u);
    z->t+=17; /* call $0041 */
    zt_z80_push(z,0x0FD4u); goto L_0041;
L_0FD4:
    CHK(0x0FD4u);
    z->t+=14; /* ld iy,$1795 */
    z->iy=(uint16_t)(0x1795u);
    goto L_0FD8;
L_0FD8:
    CHK(0x0FD8u);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x0FDBu); goto L_02B7;
L_0FDB:
    CHK(0x0FDBu);
    z->t+=19; /* ld a,(iy+0) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->iy+(0))));
    goto L_0FDE;
L_0FDE:
    CHK(0x0FDEu);
    z->t+=7; /* cp $FF */
    zt_z80_alu(z,7,0xFFu);
    goto L_0FE0;
L_0FE0:
    CHK(0x0FE0u);
    z->t+=12; /* jr z,$1045 */
    if((z->f&ZF_Z)) goto L_1045;
    z->t-=5;
    goto L_0FE2;
L_0FE2:
    CHK(0x0FE2u);
    z->t+=7; /* and $07 */
    zt_z80_alu(z,4,0x07u);
    goto L_0FE4;
L_0FE4:
    CHK(0x0FE4u);
    z->t+=4; /* ld b,a */
    z->b=(uint8_t)(z->a);
    goto L_0FE5;
L_0FE5:
    CHK(0x0FE5u);
    z->t+=19; /* ld c,(iy+2) */
    z->c=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->iy+(2))));
    goto L_0FE8;
L_0FE8:
    CHK(0x0FE8u);
    z->t+=19; /* ld e,(iy+3) */
    z->e=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->iy+(3))));
    goto L_0FEB;
L_0FEB:
    CHK(0x0FEBu);
    z->t+=7; /* ld a,$00 */
    z->a=(uint8_t)(0x00u);
    goto L_0FED;
L_0FED:
    CHK(0x0FEDu);
    z->t+=14; /* ld ix,$0F78 */
    z->ix=(uint16_t)(0x0F78u);
    goto L_0FF1;
L_0FF1:
    CHK(0x0FF1u);
    z->t+=7; /* ld d,$00 */
    z->d=(uint8_t)(0x00u);
    goto L_0FF3;
L_0FF3:
    CHK(0x0FF3u);
    z->t+=15; /* add ix,de */
    z->ix=(uint16_t)(zt_z80_add16(z,z->ix,DE));
    goto L_0FF5;
L_0FF5:
    CHK(0x0FF5u);
    z->t+=20; /* bit 0,(ix+64) */
    zt_z80_bit(z,0,zt_z80_rd(z,(uint16_t)(z->ix+(64))));
    goto L_0FF9;
L_0FF9:
    CHK(0x0FF9u);
    z->t+=12; /* jr z,$103E */
    if((z->f&ZF_Z)) goto L_103E;
    z->t-=5;
    goto L_0FFB;
L_0FFB:
    CHK(0x0FFBu);
    z->t+=17; /* call $10AA */
    zt_z80_push(z,0x0FFEu); goto L_10AA;
L_0FFE:
    CHK(0x0FFEu);
    z->t+=20; /* ld ($142F),de */
    zt_z80_wr16(z,0x142Fu,DE);
    goto L_1002;
L_1002:
    CHK(0x1002u);
    z->t+=7; /* ld d,$00 */
    z->d=(uint8_t)(0x00u);
    goto L_1004;
L_1004:
    CHK(0x1004u);
    z->t+=4; /* ld a,b */
    z->a=(uint8_t)(z->b);
    goto L_1005;
L_1005:
    CHK(0x1005u);
    z->t+=7; /* cp $03 */
    zt_z80_alu(z,7,0x03u);
    goto L_1007;
L_1007:
    CHK(0x1007u);
    z->t+=12; /* jr c,$100D */
    if((z->f&ZF_C)) goto L_100D;
    z->t-=5;
    goto L_1009;
L_1009:
    CHK(0x1009u);
    z->t+=7; /* sub $04 */
    zt_z80_alu(z,2,0x04u);
    goto L_100B;
L_100B:
    CHK(0x100Bu);
    z->t+=7; /* ld d,$02 */
    z->d=(uint8_t)(0x02u);
    goto L_100D;
L_100D:
    CHK(0x100Du);
    z->t+=4; /* ld e,a */
    z->e=(uint8_t)(z->a);
    goto L_100E;
L_100E:
    CHK(0x100Eu);
    z->t+=7; /* ld h,$40 */
    z->h=(uint8_t)(0x40u);
    goto L_1010;
L_1010:
    CHK(0x1010u);
    z->t+=15; /* push iy */
    zt_z80_push(z,z->iy);
    goto L_1012;
L_1012:
    CHK(0x1012u);
    z->t+=14; /* ld iy,$142F */
    z->iy=(uint16_t)(0x142Fu);
    goto L_1016;
L_1016:
    CHK(0x1016u);
    z->t+=7; /* ld l,$00 */
    z->l=(uint8_t)(0x00u);
    goto L_1018;
L_1018:
    CHK(0x1018u);
    z->t+=7; /* ld a,$A4 */
    z->a=(uint8_t)(0xA4u);
    goto L_101A;
L_101A:
    CHK(0x101Au);
    z->t+=4; /* add a,e */
    zt_z80_alu(z,0,z->e);
    goto L_101B;
L_101B:
    CHK(0x101Bu);
    z->t+=4; /* ld b,a */
    z->b=(uint8_t)(z->a);
    goto L_101C;
L_101C:
    CHK(0x101Cu);
    z->t+=19; /* ld c,(iy+1) */
    z->c=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->iy+(1))));
    goto L_101F;
L_101F:
    CHK(0x101Fu);
    z->t+=7; /* ld a,$80 */
    z->a=(uint8_t)(0x80u);
    goto L_1021;
L_1021:
    CHK(0x1021u);
    z->t+=7; /* and (hl) */
    zt_z80_alu(z,4,zt_z80_rd(z,HL));
    goto L_1022;
L_1022:
    CHK(0x1022u);
    z->t+=10; /* jp m,$1021 */
    if((z->f&ZF_S)) goto L_1021;
    goto L_1025;
L_1025:
    CHK(0x1025u);
    z->t+=4; /* ld l,d */
    z->l=(uint8_t)(z->d);
    goto L_1026;
L_1026:
    CHK(0x1026u);
    z->t+=7; /* ld (hl),b */
    zt_z80_wr(z,HL,(uint8_t)(z->b));
    goto L_1027;
L_1027:
    CHK(0x1027u);
    z->t+=4; /* inc l */
    z->l=(uint8_t)(zt_z80_inc8(z,z->l));
    goto L_1028;
L_1028:
    CHK(0x1028u);
    z->t+=7; /* ld (hl),c */
    zt_z80_wr(z,HL,(uint8_t)(z->c));
    goto L_1029;
L_1029:
    CHK(0x1029u);
    z->t+=7; /* ld l,$00 */
    z->l=(uint8_t)(0x00u);
    goto L_102B;
L_102B:
    CHK(0x102Bu);
    z->t+=7; /* ld a,$A0 */
    z->a=(uint8_t)(0xA0u);
    goto L_102D;
L_102D:
    CHK(0x102Du);
    z->t+=4; /* add a,e */
    zt_z80_alu(z,0,z->e);
    goto L_102E;
L_102E:
    CHK(0x102Eu);
    z->t+=4; /* ld b,a */
    z->b=(uint8_t)(z->a);
    goto L_102F;
L_102F:
    CHK(0x102Fu);
    z->t+=19; /* ld c,(iy+0) */
    z->c=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->iy+(0))));
    goto L_1032;
L_1032:
    CHK(0x1032u);
    z->t+=7; /* ld a,$80 */
    z->a=(uint8_t)(0x80u);
    goto L_1034;
L_1034:
    CHK(0x1034u);
    z->t+=7; /* and (hl) */
    zt_z80_alu(z,4,zt_z80_rd(z,HL));
    goto L_1035;
L_1035:
    CHK(0x1035u);
    z->t+=10; /* jp m,$1034 */
    if((z->f&ZF_S)) goto L_1034;
    goto L_1038;
L_1038:
    CHK(0x1038u);
    z->t+=4; /* ld l,d */
    z->l=(uint8_t)(z->d);
    goto L_1039;
L_1039:
    CHK(0x1039u);
    z->t+=7; /* ld (hl),b */
    zt_z80_wr(z,HL,(uint8_t)(z->b));
    goto L_103A;
L_103A:
    CHK(0x103Au);
    z->t+=4; /* inc l */
    z->l=(uint8_t)(zt_z80_inc8(z,z->l));
    goto L_103B;
L_103B:
    CHK(0x103Bu);
    z->t+=7; /* ld (hl),c */
    zt_z80_wr(z,HL,(uint8_t)(z->c));
    goto L_103C;
L_103C:
    CHK(0x103Cu);
    z->t+=14; /* pop iy */
    z->iy=(uint16_t)(zt_z80_pop(z));
    goto L_103E;
L_103E:
    CHK(0x103Eu);
    z->t+=10; /* ld de,$0007 */
    {uint16_t v_=(uint16_t)(0x0007u); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_1041;
L_1041:
    CHK(0x1041u);
    z->t+=15; /* add iy,de */
    z->iy=(uint16_t)(zt_z80_add16(z,z->iy,DE));
    goto L_1043;
L_1043:
    CHK(0x1043u);
    z->t+=12; /* jr $0FD8 */
    goto L_0FD8;
L_1045:
    CHK(0x1045u);
    z->t+=14; /* ld iy,$17C0 */
    z->iy=(uint16_t)(0x17C0u);
    goto L_1049;
L_1049:
    CHK(0x1049u);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x104Cu); goto L_02B7;
L_104C:
    CHK(0x104Cu);
    z->t+=19; /* ld a,(iy+0) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->iy+(0))));
    goto L_104F;
L_104F:
    CHK(0x104Fu);
    z->t+=7; /* cp $FF */
    zt_z80_alu(z,7,0xFFu);
    goto L_1051;
L_1051:
    CHK(0x1051u);
    z->t+=12; /* jr z,$109C */
    if((z->f&ZF_Z)) goto L_109C;
    z->t-=5;
    goto L_1053;
L_1053:
    CHK(0x1053u);
    z->t+=7; /* and $07 */
    zt_z80_alu(z,4,0x07u);
    goto L_1055;
L_1055:
    CHK(0x1055u);
    z->t+=4; /* ld b,a */
    z->b=(uint8_t)(z->a);
    goto L_1056;
L_1056:
    CHK(0x1056u);
    z->t+=19; /* ld c,(iy+2) */
    z->c=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->iy+(2))));
    goto L_1059;
L_1059:
    CHK(0x1059u);
    z->t+=19; /* ld e,(iy+3) */
    z->e=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->iy+(3))));
    goto L_105C;
L_105C:
    CHK(0x105Cu);
    z->t+=7; /* ld a,$01 */
    z->a=(uint8_t)(0x01u);
    goto L_105E;
L_105E:
    CHK(0x105Eu);
    z->t+=14; /* ld ix,$0F78 */
    z->ix=(uint16_t)(0x0F78u);
    goto L_1062;
L_1062:
    CHK(0x1062u);
    z->t+=7; /* ld d,$00 */
    z->d=(uint8_t)(0x00u);
    goto L_1064;
L_1064:
    CHK(0x1064u);
    z->t+=15; /* add ix,de */
    z->ix=(uint16_t)(zt_z80_add16(z,z->ix,DE));
    goto L_1066;
L_1066:
    CHK(0x1066u);
    z->t+=20; /* bit 0,(ix+64) */
    zt_z80_bit(z,0,zt_z80_rd(z,(uint16_t)(z->ix+(64))));
    goto L_106A;
L_106A:
    CHK(0x106Au);
    z->t+=12; /* jr z,$1095 */
    if((z->f&ZF_Z)) goto L_1095;
    z->t-=5;
    goto L_106C;
L_106C:
    CHK(0x106Cu);
    z->t+=17; /* call $10AA */
    zt_z80_push(z,0x106Fu); goto L_10AA;
L_106F:
    CHK(0x106Fu);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x1072u); goto L_02B7;
L_1072:
    CHK(0x1072u);
    z->t+=8; /* rrc b */
    z->b=(uint8_t)(zt_z80_rot(z,1,z->b));
    goto L_1074;
L_1074:
    CHK(0x1074u);
    z->t+=8; /* rrc b */
    z->b=(uint8_t)(zt_z80_rot(z,1,z->b));
    goto L_1076;
L_1076:
    CHK(0x1076u);
    z->t+=8; /* rrc b */
    z->b=(uint8_t)(zt_z80_rot(z,1,z->b));
    goto L_1078;
L_1078:
    CHK(0x1078u);
    z->t+=4; /* ld a,e */
    z->a=(uint8_t)(z->e);
    goto L_1079;
L_1079:
    CHK(0x1079u);
    z->t+=7; /* and $0F */
    zt_z80_alu(z,4,0x0Fu);
    goto L_107B;
L_107B:
    CHK(0x107Bu);
    z->t+=7; /* or $80 */
    zt_z80_alu(z,6,0x80u);
    goto L_107D;
L_107D:
    CHK(0x107Du);
    z->t+=4; /* or b */
    zt_z80_alu(z,6,z->b);
    goto L_107E;
L_107E:
    CHK(0x107Eu);
    z->t+=13; /* ld ($7F11),a */
    zt_z80_wr(z,0x7F11u,z->a);
    goto L_1081;
L_1081:
    CHK(0x1081u);
    z->t+=8; /* srl d */
    z->d=(uint8_t)(zt_z80_rot(z,7,z->d));
    goto L_1083;
L_1083:
    CHK(0x1083u);
    z->t+=8; /* rr e */
    z->e=(uint8_t)(zt_z80_rot(z,3,z->e));
    goto L_1085;
L_1085:
    CHK(0x1085u);
    z->t+=8; /* srl d */
    z->d=(uint8_t)(zt_z80_rot(z,7,z->d));
    goto L_1087;
L_1087:
    CHK(0x1087u);
    z->t+=8; /* rr e */
    z->e=(uint8_t)(zt_z80_rot(z,3,z->e));
    goto L_1089;
L_1089:
    CHK(0x1089u);
    z->t+=8; /* srl d */
    z->d=(uint8_t)(zt_z80_rot(z,7,z->d));
    goto L_108B;
L_108B:
    CHK(0x108Bu);
    z->t+=8; /* rr e */
    z->e=(uint8_t)(zt_z80_rot(z,3,z->e));
    goto L_108D;
L_108D:
    CHK(0x108Du);
    z->t+=8; /* srl d */
    z->d=(uint8_t)(zt_z80_rot(z,7,z->d));
    goto L_108F;
L_108F:
    CHK(0x108Fu);
    z->t+=8; /* rr e */
    z->e=(uint8_t)(zt_z80_rot(z,3,z->e));
    goto L_1091;
L_1091:
    CHK(0x1091u);
    z->t+=4; /* ld a,e */
    z->a=(uint8_t)(z->e);
    goto L_1092;
L_1092:
    CHK(0x1092u);
    z->t+=13; /* ld ($7F11),a */
    zt_z80_wr(z,0x7F11u,z->a);
    goto L_1095;
L_1095:
    CHK(0x1095u);
    z->t+=10; /* ld de,$0007 */
    {uint16_t v_=(uint16_t)(0x0007u); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_1098;
L_1098:
    CHK(0x1098u);
    z->t+=15; /* add iy,de */
    z->iy=(uint16_t)(zt_z80_add16(z,z->iy,DE));
    goto L_109A;
L_109A:
    CHK(0x109Au);
    z->t+=12; /* jr $1049 */
    goto L_1049;
L_109C:
    CHK(0x109Cu);
    z->t+=10; /* ld hl,$0FB8 */
    {uint16_t v_=(uint16_t)(0x0FB8u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_109F;
L_109F:
    CHK(0x109Fu);
    z->t+=7; /* ld a,$10 */
    z->a=(uint8_t)(0x10u);
    goto L_10A1;
L_10A1:
    CHK(0x10A1u);
    z->t+=10; /* ld (hl),$00 */
    zt_z80_wr(z,HL,(uint8_t)(0x00u));
    goto L_10A3;
L_10A3:
    CHK(0x10A3u);
    z->t+=6; /* inc hl */
    {uint16_t v_=(uint16_t)(HL+1u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_10A4;
L_10A4:
    CHK(0x10A4u);
    z->t+=4; /* dec a */
    z->a=(uint8_t)(zt_z80_dec8(z,z->a));
    goto L_10A5;
L_10A5:
    CHK(0x10A5u);
    z->t+=12; /* jr nz,$10A1 */
    if(!(z->f&ZF_Z)) goto L_10A1;
    z->t-=5;
    goto L_10A7;
L_10A7:
    CHK(0x10A7u);
    z->t+=10; /* ret */
    z->pc=zt_z80_pop(z); goto dispatch;
L_10AA:
    CHK(0x10AAu);
    z->t+=11; /* push bc */
    zt_z80_push(z,BC);
    goto L_10AB;
L_10AB:
    CHK(0x10ABu);
    z->t+=11; /* push hl */
    zt_z80_push(z,HL);
    goto L_10AC;
L_10AC:
    CHK(0x10ACu);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x10AFu); goto L_02B7;
L_10AF:
    CHK(0x10AFu);
    z->t+=4; /* ld b,a */
    z->b=(uint8_t)(z->a);
    goto L_10B0;
L_10B0:
    CHK(0x10B0u);
    z->t+=19; /* ld a,(ix+0) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(0))));
    goto L_10B3;
L_10B3:
    CHK(0x10B3u);
    z->t+=19; /* add a,(ix+32) */
    zt_z80_alu(z,0,zt_z80_rd(z,(uint16_t)(z->ix+(32))));
    goto L_10B6;
L_10B6:
    CHK(0x10B6u);
    z->t+=4; /* ld e,a */
    z->e=(uint8_t)(z->a);
    goto L_10B7;
L_10B7:
    CHK(0x10B7u);
    z->t+=19; /* ld a,(ix+16) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(16))));
    goto L_10BA;
L_10BA:
    CHK(0x10BAu);
    z->t+=19; /* adc a,(ix+48) */
    zt_z80_alu(z,1,zt_z80_rd(z,(uint16_t)(z->ix+(48))));
    goto L_10BD;
L_10BD:
    CHK(0x10BDu);
    z->t+=4; /* ld d,a */
    z->d=(uint8_t)(z->a);
    goto L_10BE;
L_10BE:
    CHK(0x10BEu);
    z->t+=20; /* ld ($10A8),de */
    zt_z80_wr16(z,0x10A8u,DE);
    goto L_10C2;
L_10C2:
    CHK(0x10C2u);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x10C5u); goto L_02B7;
L_10C5:
    CHK(0x10C5u);
    z->t+=4; /* ld a,c */
    z->a=(uint8_t)(z->c);
    goto L_10C6;
L_10C6:
    CHK(0x10C6u);
    z->t+=4; /* add a,d */
    zt_z80_alu(z,0,z->d);
    goto L_10C7;
L_10C7:
    CHK(0x10C7u);
    z->t+=7; /* cp $60 */
    zt_z80_alu(z,7,0x60u);
    goto L_10C9;
L_10C9:
    CHK(0x10C9u);
    z->t+=12; /* jr c,$10DD */
    if((z->f&ZF_C)) goto L_10DD;
    z->t-=5;
    goto L_10CB;
L_10CB:
    CHK(0x10CBu);
    z->t+=8; /* bit 7,d */
    zt_z80_bit(z,7,z->d);
    goto L_10CD;
L_10CD:
    CHK(0x10CDu);
    z->t+=12; /* jr z,$10D6 */
    if((z->f&ZF_Z)) goto L_10D6;
    z->t-=5;
    goto L_10CF;
L_10CF:
    CHK(0x10CFu);
    z->t+=7; /* ld a,$00 */
    z->a=(uint8_t)(0x00u);
    goto L_10D1;
L_10D1:
    CHK(0x10D1u);
    z->t+=13; /* ld ($10A8),a */
    zt_z80_wr(z,0x10A8u,z->a);
    goto L_10D4;
L_10D4:
    CHK(0x10D4u);
    z->t+=12; /* jr $10DD */
    goto L_10DD;
L_10D6:
    CHK(0x10D6u);
    z->t+=7; /* ld a,$FF */
    z->a=(uint8_t)(0xFFu);
    goto L_10D8;
L_10D8:
    CHK(0x10D8u);
    z->t+=13; /* ld ($10A8),a */
    zt_z80_wr(z,0x10A8u,z->a);
    goto L_10DB;
L_10DB:
    CHK(0x10DBu);
    z->t+=7; /* ld a,$5F */
    z->a=(uint8_t)(0x5Fu);
    goto L_10DD;
L_10DD:
    CHK(0x10DDu);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x10E0u); goto L_02B7;
L_10E0:
    CHK(0x10E0u);
    z->t+=8; /* bit 0,b */
    zt_z80_bit(z,0,z->b);
    goto L_10E2;
L_10E2:
    CHK(0x10E2u);
    z->t+=12; /* jr nz,$1104 */
    if(!(z->f&ZF_Z)) goto L_1104;
    z->t-=5;
    goto L_10E4;
L_10E4:
    CHK(0x10E4u);
    z->t+=7; /* ld c,$00 */
    z->c=(uint8_t)(0x00u);
    goto L_10E6;
L_10E6:
    CHK(0x10E6u);
    z->t+=7; /* cp $30 */
    zt_z80_alu(z,7,0x30u);
    goto L_10E8;
L_10E8:
    CHK(0x10E8u);
    z->t+=12; /* jr c,$10EE */
    if((z->f&ZF_C)) goto L_10EE;
    z->t-=5;
    goto L_10EA;
L_10EA:
    CHK(0x10EAu);
    z->t+=7; /* sub $30 */
    zt_z80_alu(z,2,0x30u);
    goto L_10EC;
L_10EC:
    CHK(0x10ECu);
    z->t+=8; /* set 2,c */
    z->c=(uint8_t)(z->c|(1u<<2));
    goto L_10EE;
L_10EE:
    CHK(0x10EEu);
    z->t+=7; /* cp $18 */
    zt_z80_alu(z,7,0x18u);
    goto L_10F0;
L_10F0:
    CHK(0x10F0u);
    z->t+=12; /* jr c,$10F6 */
    if((z->f&ZF_C)) goto L_10F6;
    z->t-=5;
    goto L_10F2;
L_10F2:
    CHK(0x10F2u);
    z->t+=7; /* sub $18 */
    zt_z80_alu(z,2,0x18u);
    goto L_10F4;
L_10F4:
    CHK(0x10F4u);
    z->t+=8; /* set 1,c */
    z->c=(uint8_t)(z->c|(1u<<1));
    goto L_10F6;
L_10F6:
    CHK(0x10F6u);
    z->t+=7; /* cp $0C */
    zt_z80_alu(z,7,0x0Cu);
    goto L_10F8;
L_10F8:
    CHK(0x10F8u);
    z->t+=12; /* jr c,$10FE */
    if((z->f&ZF_C)) goto L_10FE;
    z->t-=5;
    goto L_10FA;
L_10FA:
    CHK(0x10FAu);
    z->t+=7; /* sub $0C */
    zt_z80_alu(z,2,0x0Cu);
    goto L_10FC;
L_10FC:
    CHK(0x10FCu);
    z->t+=8; /* set 0,c */
    z->c=(uint8_t)(z->c|(1u<<0));
    goto L_10FE;
L_10FE:
    CHK(0x10FEu);
    z->t+=14; /* ld ix,$116A */
    z->ix=(uint16_t)(0x116Au);
    goto L_1102;
L_1102:
    CHK(0x1102u);
    z->t+=12; /* jr $1111 */
    goto L_1111;
L_1104:
    CHK(0x1104u);
    z->t+=7; /* sub $21 */
    zt_z80_alu(z,2,0x21u);
    goto L_1106;
L_1106:
    CHK(0x1106u);
    z->t+=12; /* jr nc,$110D */
    if(!(z->f&ZF_C)) goto L_110D;
    z->t-=5;
    goto L_1108;
L_1108:
    CHK(0x1108u);
    z->t+=7; /* ld a,$00 */
    z->a=(uint8_t)(0x00u);
    goto L_110A;
L_110A:
    CHK(0x110Au);
    z->t+=13; /* ld ($10A8),a */
    zt_z80_wr(z,0x10A8u,z->a);
    goto L_110D;
L_110D:
    CHK(0x110Du);
    z->t+=14; /* ld ix,$1184 */
    z->ix=(uint16_t)(0x1184u);
    goto L_1111;
L_1111:
    CHK(0x1111u);
    z->t+=4; /* rlca */
    {unsigned c_=z->a>>7; z->a=(uint8_t)((z->a<<1)|c_); z->f=(uint8_t)((z->f&(ZF_S|ZF_Z|ZF_P))|(z->a&(ZF_X|ZF_Y))|c_);}
    goto L_1112;
L_1112:
    CHK(0x1112u);
    z->t+=4; /* ld e,a */
    z->e=(uint8_t)(z->a);
    goto L_1113;
L_1113:
    CHK(0x1113u);
    z->t+=7; /* ld d,$00 */
    z->d=(uint8_t)(0x00u);
    goto L_1115;
L_1115:
    CHK(0x1115u);
    z->t+=15; /* add ix,de */
    z->ix=(uint16_t)(zt_z80_add16(z,z->ix,DE));
    goto L_1117;
L_1117:
    CHK(0x1117u);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x111Au); goto L_02B7;
L_111A:
    CHK(0x111Au);
    z->t+=19; /* ld a,(ix+2) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(2))));
    goto L_111D;
L_111D:
    CHK(0x111Du);
    z->t+=19; /* sub (ix+0) */
    zt_z80_alu(z,2,zt_z80_rd(z,(uint16_t)(z->ix+(0))));
    goto L_1120;
L_1120:
    CHK(0x1120u);
    z->t+=4; /* ld e,a */
    z->e=(uint8_t)(z->a);
    goto L_1121;
L_1121:
    CHK(0x1121u);
    z->t+=19; /* ld a,(ix+3) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(3))));
    goto L_1124;
L_1124:
    CHK(0x1124u);
    z->t+=19; /* sbc a,(ix+1) */
    zt_z80_alu(z,3,zt_z80_rd(z,(uint16_t)(z->ix+(1))));
    goto L_1127;
L_1127:
    CHK(0x1127u);
    z->t+=4; /* ld d,a */
    z->d=(uint8_t)(z->a);
    goto L_1128;
L_1128:
    CHK(0x1128u);
    z->t+=13; /* ld a,($10A8) */
    z->a=zt_z80_rd(z,0x10A8u);
    goto L_112B;
L_112B:
    CHK(0x112Bu);
    z->t+=17; /* call $115B */
    zt_z80_push(z,0x112Eu); goto L_115B;
L_112E:
    CHK(0x112Eu);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x1131u); goto L_02B7;
L_1131:
    CHK(0x1131u);
    z->t+=7; /* ld l,$00 */
    z->l=(uint8_t)(0x00u);
    goto L_1133;
L_1133:
    CHK(0x1133u);
    z->t+=8; /* bit 7,h */
    zt_z80_bit(z,7,z->h);
    goto L_1135;
L_1135:
    CHK(0x1135u);
    z->t+=12; /* jr z,$1139 */
    if((z->f&ZF_Z)) goto L_1139;
    z->t-=5;
    goto L_1137;
L_1137:
    CHK(0x1137u);
    z->t+=7; /* ld l,$FF */
    z->l=(uint8_t)(0xFFu);
    goto L_1139;
L_1139:
    CHK(0x1139u);
    z->t+=19; /* ld a,(ix+0) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(0))));
    goto L_113C;
L_113C:
    CHK(0x113Cu);
    z->t+=4; /* add a,h */
    zt_z80_alu(z,0,z->h);
    goto L_113D;
L_113D:
    CHK(0x113Du);
    z->t+=4; /* ld e,a */
    z->e=(uint8_t)(z->a);
    goto L_113E;
L_113E:
    CHK(0x113Eu);
    z->t+=19; /* ld a,(ix+1) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(1))));
    goto L_1141;
L_1141:
    CHK(0x1141u);
    z->t+=4; /* adc a,l */
    zt_z80_alu(z,1,z->l);
    goto L_1142;
L_1142:
    CHK(0x1142u);
    z->t+=4; /* ld d,a */
    z->d=(uint8_t)(z->a);
    goto L_1143;
L_1143:
    CHK(0x1143u);
    z->t+=8; /* bit 0,b */
    zt_z80_bit(z,0,z->b);
    goto L_1145;
L_1145:
    CHK(0x1145u);
    z->t+=12; /* jr nz,$114D */
    if(!(z->f&ZF_Z)) goto L_114D;
    z->t-=5;
    goto L_1147;
L_1147:
    CHK(0x1147u);
    z->t+=4; /* ld a,c */
    z->a=(uint8_t)(z->c);
    goto L_1148;
L_1148:
    CHK(0x1148u);
    z->t+=4; /* rlca */
    {unsigned c_=z->a>>7; z->a=(uint8_t)((z->a<<1)|c_); z->f=(uint8_t)((z->f&(ZF_S|ZF_Z|ZF_P))|(z->a&(ZF_X|ZF_Y))|c_);}
    goto L_1149;
L_1149:
    CHK(0x1149u);
    z->t+=4; /* rlca */
    {unsigned c_=z->a>>7; z->a=(uint8_t)((z->a<<1)|c_); z->f=(uint8_t)((z->f&(ZF_S|ZF_Z|ZF_P))|(z->a&(ZF_X|ZF_Y))|c_);}
    goto L_114A;
L_114A:
    CHK(0x114Au);
    z->t+=4; /* rlca */
    {unsigned c_=z->a>>7; z->a=(uint8_t)((z->a<<1)|c_); z->f=(uint8_t)((z->f&(ZF_S|ZF_Z|ZF_P))|(z->a&(ZF_X|ZF_Y))|c_);}
    goto L_114B;
L_114B:
    CHK(0x114Bu);
    z->t+=4; /* or d */
    zt_z80_alu(z,6,z->d);
    goto L_114C;
L_114C:
    CHK(0x114Cu);
    z->t+=4; /* ld d,a */
    z->d=(uint8_t)(z->a);
    goto L_114D;
L_114D:
    CHK(0x114Du);
    z->t+=10; /* pop hl */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_114E;
L_114E:
    CHK(0x114Eu);
    z->t+=10; /* pop bc */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->b=(uint8_t)(v_>>8); z->c=(uint8_t)v_;}
    goto L_114F;
L_114F:
    CHK(0x114Fu);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x1152u); goto L_02B7;
L_1152:
    CHK(0x1152u);
    z->t+=10; /* ret */
    z->pc=zt_z80_pop(z); goto dispatch;
L_1153:
    CHK(0x1153u);
    z->t+=10; /* ld hl,$188A */
    {uint16_t v_=(uint16_t)(0x188Au); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_1156;
L_1156:
    CHK(0x1156u);
    z->t+=10; /* ld de,$0027 */
    {uint16_t v_=(uint16_t)(0x0027u); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_1159;
L_1159:
    CHK(0x1159u);
    z->t+=12; /* jr $115E */
    goto L_115E;
L_115B:
    CHK(0x115Bu);
    z->t+=10; /* ld hl,$0000 */
    {uint16_t v_=(uint16_t)(0x0000u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_115E;
L_115E:
    CHK(0x115Eu);
    z->t+=8; /* srl a */
    z->a=(uint8_t)(zt_z80_rot(z,7,z->a));
    goto L_1160;
L_1160:
    CHK(0x1160u);
    z->t+=12; /* jr nc,$1163 */
    if(!(z->f&ZF_C)) goto L_1163;
    z->t-=5;
    goto L_1162;
L_1162:
    CHK(0x1162u);
    z->t+=11; /* add hl,de */
    {uint16_t v_=(uint16_t)(zt_z80_add16(z,HL,DE)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_1163;
L_1163:
    CHK(0x1163u);
    z->t+=11; /* ret z */
    if((z->f&ZF_Z)){ z->pc=zt_z80_pop(z); goto dispatch; } z->t-=6;
    goto L_1164;
L_1164:
    CHK(0x1164u);
    z->t+=8; /* sla e */
    z->e=(uint8_t)(zt_z80_rot(z,4,z->e));
    goto L_1166;
L_1166:
    CHK(0x1166u);
    z->t+=8; /* rl d */
    z->d=(uint8_t)(zt_z80_rot(z,2,z->d));
    goto L_1168;
L_1168:
    CHK(0x1168u);
    z->t+=12; /* jr $115E */
    goto L_115E;
L_1208:
    CHK(0x1208u);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x120Bu); goto L_02B7;
L_120B:
    CHK(0x120Bu);
    z->t+=13; /* ld a,($15D1) */
    z->a=zt_z80_rd(z,0x15D1u);
    goto L_120E;
L_120E:
    CHK(0x120Eu);
    z->t+=19; /* add a,(ix+30) */
    zt_z80_alu(z,0,zt_z80_rd(z,(uint16_t)(z->ix+(30))));
    goto L_1211;
L_1211:
    CHK(0x1211u);
    z->t+=10; /* jp p,$1216 */
    if(!(z->f&ZF_S)) goto L_1216;
    goto L_1214;
L_1214:
    CHK(0x1214u);
    z->t+=7; /* ld a,$7F */
    z->a=(uint8_t)(0x7Fu);
    goto L_1216;
L_1216:
    CHK(0x1216u);
    z->t+=13; /* ld ($1207),a */
    zt_z80_wr(z,0x1207u,z->a);
    goto L_1219;
L_1219:
    CHK(0x1219u);
    z->t+=20; /* ld ($1204),bc */
    zt_z80_wr16(z,0x1204u,BC);
    goto L_121D;
L_121D:
    CHK(0x121Du);
    z->t+=17; /* call $0302 */
    zt_z80_push(z,0x1220u); goto L_0302;
L_1220:
    CHK(0x1220u);
    z->t+=17; /* call $0041 */
    zt_z80_push(z,0x1223u); goto L_0041;
L_1223:
    CHK(0x1223u);
    z->t+=16; /* ld hl,($0456) */
    {uint16_t v_=(uint16_t)(zt_z80_rd16(z,0x0456u)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_1226;
L_1226:
    CHK(0x1226u);
    z->t+=7; /* ld a,(hl) */
    z->a=(uint8_t)(zt_z80_rd(z,HL));
    goto L_1227;
L_1227:
    CHK(0x1227u);
    z->t+=7; /* cp $00 */
    zt_z80_alu(z,7,0x00u);
    goto L_1229;
L_1229:
    CHK(0x1229u);
    z->t+=10; /* jp z,$1431 */
    if((z->f&ZF_Z)) goto L_1431;
    goto L_122C;
L_122C:
    CHK(0x122Cu);
    z->t+=7; /* cp $01 */
    zt_z80_alu(z,7,0x01u);
    goto L_122E;
L_122E:
    CHK(0x122Eu);
    z->t+=10; /* jp z,$12F9 */
    if((z->f&ZF_Z)) goto L_12F9;
    goto L_1231;
L_1231:
    CHK(0x1231u);
    z->t+=7; /* cp $02 */
    zt_z80_alu(z,7,0x02u);
    goto L_1233;
L_1233:
    CHK(0x1233u);
    z->t+=10; /* jp z,$1245 */
    if((z->f&ZF_Z)) goto L_1245;
    goto L_1236;
L_1236:
    CHK(0x1236u);
    z->t+=7; /* cp $03 */
    zt_z80_alu(z,7,0x03u);
    goto L_1238;
L_1238:
    CHK(0x1238u);
    z->t+=10; /* jp z,$123C */
    if((z->f&ZF_Z)) goto L_123C;
    goto L_123B;
L_123B:
    CHK(0x123Bu);
    z->t+=10; /* ret */
    z->pc=zt_z80_pop(z); goto dispatch;
L_123C:
    CHK(0x123Cu);
    z->t+=14; /* ld iy,$17D6 */
    z->iy=(uint16_t)(0x17D6u);
    goto L_1240;
L_1240:
    CHK(0x1240u);
    z->t+=17; /* call $1845 */
    zt_z80_push(z,0x1243u); goto L_1845;
L_1243:
    CHK(0x1243u);
    z->t+=12; /* jr $124C */
    goto L_124C;
L_1245:
    CHK(0x1245u);
    z->t+=14; /* ld iy,$17C0 */
    z->iy=(uint16_t)(0x17C0u);
    goto L_1249;
L_1249:
    CHK(0x1249u);
    z->t+=17; /* call $17E2 */
    zt_z80_push(z,0x124Cu); goto L_17E2;
L_124C:
    CHK(0x124Cu);
    z->t+=7; /* cp $FF */
    zt_z80_alu(z,7,0xFFu);
    goto L_124E;
L_124E:
    CHK(0x124Eu);
    z->t+=11; /* ret z */
    if((z->f&ZF_Z)){ z->pc=zt_z80_pop(z); goto dispatch; } z->t-=6;
    goto L_124F;
L_124F:
    CHK(0x124Fu);
    z->t+=17; /* call $165B */
    zt_z80_push(z,0x1252u); goto L_165B;
L_1252:
    CHK(0x1252u);
    z->t+=7; /* ld a,$01 */
    z->a=(uint8_t)(0x01u);
    goto L_1254;
L_1254:
    CHK(0x1254u);
    z->t+=4; /* ld e,b */
    z->e=(uint8_t)(z->b);
    goto L_1255;
L_1255:
    CHK(0x1255u);
    z->t+=14; /* ld ix,$0F78 */
    z->ix=(uint16_t)(0x0F78u);
    goto L_1259;
L_1259:
    CHK(0x1259u);
    z->t+=7; /* ld d,$00 */
    z->d=(uint8_t)(0x00u);
    goto L_125B;
L_125B:
    CHK(0x125Bu);
    z->t+=15; /* add ix,de */
    z->ix=(uint16_t)(zt_z80_add16(z,z->ix,DE));
    goto L_125D;
L_125D:
    CHK(0x125Du);
    z->t+=17; /* call $10AA */
    zt_z80_push(z,0x1260u); goto L_10AA;
L_1260:
    CHK(0x1260u);
    z->t+=20; /* ld ix,($0456) */
    z->ix=(uint16_t)(zt_z80_rd16(z,0x0456u));
    goto L_1264;
L_1264:
    CHK(0x1264u);
    z->t+=10; /* inc ix */
    z->ix=(uint16_t)(z->ix+1u);
    goto L_1266;
L_1266:
    CHK(0x1266u);
    z->t+=13; /* ld a,($1206) */
    z->a=zt_z80_rd(z,0x1206u);
    goto L_1269;
L_1269:
    CHK(0x1269u);
    z->t+=4; /* ld c,a */
    z->c=(uint8_t)(z->a);
    goto L_126A;
L_126A:
    CHK(0x126Au);
    z->t+=7; /* ld b,$00 */
    z->b=(uint8_t)(0x00u);
    goto L_126C;
L_126C:
    CHK(0x126Cu);
    z->t+=14; /* ld iy,$0009 */
    z->iy=(uint16_t)(0x0009u);
    goto L_1270;
L_1270:
    CHK(0x1270u);
    z->t+=15; /* add iy,bc */
    z->iy=(uint16_t)(zt_z80_add16(z,z->iy,BC));
    goto L_1272;
L_1272:
    CHK(0x1272u);
    z->t+=4; /* ld a,e */
    z->a=(uint8_t)(z->e);
    goto L_1273;
L_1273:
    CHK(0x1273u);
    z->t+=7; /* and $0F */
    zt_z80_alu(z,4,0x0Fu);
    goto L_1275;
L_1275:
    CHK(0x1275u);
    z->t+=19; /* ld (iy+28),a */
    zt_z80_wr(z,(uint16_t)(z->iy+(28)),z->a);
    goto L_1278;
L_1278:
    CHK(0x1278u);
    z->t+=8; /* srl d */
    z->d=(uint8_t)(zt_z80_rot(z,7,z->d));
    goto L_127A;
L_127A:
    CHK(0x127Au);
    z->t+=8; /* rr e */
    z->e=(uint8_t)(zt_z80_rot(z,3,z->e));
    goto L_127C;
L_127C:
    CHK(0x127Cu);
    z->t+=8; /* srl d */
    z->d=(uint8_t)(zt_z80_rot(z,7,z->d));
    goto L_127E;
L_127E:
    CHK(0x127Eu);
    z->t+=8; /* rr e */
    z->e=(uint8_t)(zt_z80_rot(z,3,z->e));
    goto L_1280;
L_1280:
    CHK(0x1280u);
    z->t+=8; /* srl d */
    z->d=(uint8_t)(zt_z80_rot(z,7,z->d));
    goto L_1282;
L_1282:
    CHK(0x1282u);
    z->t+=8; /* rr e */
    z->e=(uint8_t)(zt_z80_rot(z,3,z->e));
    goto L_1284;
L_1284:
    CHK(0x1284u);
    z->t+=8; /* srl d */
    z->d=(uint8_t)(zt_z80_rot(z,7,z->d));
    goto L_1286;
L_1286:
    CHK(0x1286u);
    z->t+=8; /* rr e */
    z->e=(uint8_t)(zt_z80_rot(z,3,z->e));
    goto L_1288;
L_1288:
    CHK(0x1288u);
    z->t+=19; /* ld (iy+32),e */
    zt_z80_wr(z,(uint16_t)(z->iy+(32)),z->e);
    goto L_128B;
L_128B:
    CHK(0x128Bu);
    z->t+=13; /* ld a,($1206) */
    z->a=zt_z80_rd(z,0x1206u);
    goto L_128E;
L_128E:
    CHK(0x128Eu);
    z->t+=7; /* cp $03 */
    zt_z80_alu(z,7,0x03u);
    goto L_1290;
L_1290:
    CHK(0x1290u);
    z->t+=12; /* jr nz,$12C6 */
    if(!(z->f&ZF_Z)) goto L_12C6;
    z->t-=5;
    goto L_1292;
L_1292:
    CHK(0x1292u);
    z->t+=10; /* ld hl,$17CE */
    {uint16_t v_=(uint16_t)(0x17CEu); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_1295;
L_1295:
    CHK(0x1295u);
    z->t+=15; /* res 5,(hl) */
    {uint16_t a_=HL; zt_z80_wr(z,a_,(uint8_t)(zt_z80_rd(z,a_)&(uint8_t)~(1u<<5)));}
    goto L_1297;
L_1297:
    CHK(0x1297u);
    z->t+=19; /* ld a,(ix-1) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(-1))));
    goto L_129A;
L_129A:
    CHK(0x129Au);
    z->t+=7; /* and $03 */
    zt_z80_alu(z,4,0x03u);
    goto L_129C;
L_129C:
    CHK(0x129Cu);
    z->t+=7; /* cp $03 */
    zt_z80_alu(z,7,0x03u);
    goto L_129E;
L_129E:
    CHK(0x129Eu);
    z->t+=12; /* jr nz,$12C0 */
    if(!(z->f&ZF_Z)) goto L_12C0;
    z->t-=5;
    goto L_12A0;
L_12A0:
    CHK(0x12A0u);
    z->t+=10; /* ld hl,$7F11 */
    {uint16_t v_=(uint16_t)(0x7F11u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_12A3;
L_12A3:
    CHK(0x12A3u);
    z->t+=19; /* ld a,(iy+28) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->iy+(28))));
    goto L_12A6;
L_12A6:
    CHK(0x12A6u);
    z->t+=7; /* or $C0 */
    zt_z80_alu(z,6,0xC0u);
    goto L_12A8;
L_12A8:
    CHK(0x12A8u);
    z->t+=7; /* ld (hl),a */
    zt_z80_wr(z,HL,(uint8_t)(z->a));
    goto L_12A9;
L_12A9:
    CHK(0x12A9u);
    z->t+=19; /* ld a,(iy+32) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->iy+(32))));
    goto L_12AC;
L_12AC:
    CHK(0x12ACu);
    z->t+=7; /* ld (hl),a */
    zt_z80_wr(z,HL,(uint8_t)(z->a));
    goto L_12AD;
L_12AD:
    CHK(0x12ADu);
    z->t+=10; /* ld hl,$17CE */
    {uint16_t v_=(uint16_t)(0x17CEu); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_12B0;
L_12B0:
    CHK(0x12B0u);
    z->t+=10; /* ld (hl),$A2 */
    zt_z80_wr(z,HL,(uint8_t)(0xA2u));
    goto L_12B2;
L_12B2:
    CHK(0x12B2u);
    z->t+=6; /* inc hl */
    {uint16_t v_=(uint16_t)(HL+1u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_12B3;
L_12B3:
    CHK(0x12B3u);
    z->t+=6; /* inc hl */
    {uint16_t v_=(uint16_t)(HL+1u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_12B4;
L_12B4:
    CHK(0x12B4u);
    z->t+=20; /* ld bc,($1204) */
    {uint16_t v_=(uint16_t)(zt_z80_rd16(z,0x1204u)); z->b=(uint8_t)(v_>>8); z->c=(uint8_t)v_;}
    goto L_12B8;
L_12B8:
    CHK(0x12B8u);
    z->t+=7; /* ld (hl),c */
    zt_z80_wr(z,HL,(uint8_t)(z->c));
    goto L_12B9;
L_12B9:
    CHK(0x12B9u);
    z->t+=6; /* inc hl */
    {uint16_t v_=(uint16_t)(HL+1u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_12BA;
L_12BA:
    CHK(0x12BAu);
    z->t+=7; /* ld (hl),b */
    zt_z80_wr(z,HL,(uint8_t)(z->b));
    goto L_12BB;
L_12BB:
    CHK(0x12BBu);
    z->t+=10; /* ld hl,$000B */
    {uint16_t v_=(uint16_t)(0x000Bu); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_12BE;
L_12BE:
    CHK(0x12BEu);
    z->t+=10; /* ld (hl),$04 */
    zt_z80_wr(z,HL,(uint8_t)(0x04u));
    goto L_12C0;
L_12C0:
    CHK(0x12C0u);
    z->t+=19; /* ld a,(ix+0) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(0))));
    goto L_12C3;
L_12C3:
    CHK(0x12C3u);
    z->t+=19; /* ld (iy+28),a */
    zt_z80_wr(z,(uint16_t)(z->iy+(28)),z->a);
    goto L_12C6;
L_12C6:
    CHK(0x12C6u);
    z->t+=19; /* ld a,(ix+1) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(1))));
    goto L_12C9;
L_12C9:
    CHK(0x12C9u);
    z->t+=19; /* ld (iy+8),a */
    zt_z80_wr(z,(uint16_t)(z->iy+(8)),z->a);
    goto L_12CC;
L_12CC:
    CHK(0x12CCu);
    z->t+=19; /* ld a,(ix+2) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(2))));
    goto L_12CF;
L_12CF:
    CHK(0x12CFu);
    z->t+=8; /* sla a */
    z->a=(uint8_t)(zt_z80_rot(z,4,z->a));
    goto L_12D1;
L_12D1:
    CHK(0x12D1u);
    z->t+=8; /* sla a */
    z->a=(uint8_t)(zt_z80_rot(z,4,z->a));
    goto L_12D3;
L_12D3:
    CHK(0x12D3u);
    z->t+=8; /* sla a */
    z->a=(uint8_t)(zt_z80_rot(z,4,z->a));
    goto L_12D5;
L_12D5:
    CHK(0x12D5u);
    z->t+=8; /* sla a */
    z->a=(uint8_t)(zt_z80_rot(z,4,z->a));
    goto L_12D7;
L_12D7:
    CHK(0x12D7u);
    z->t+=19; /* ld (iy+16),a */
    zt_z80_wr(z,(uint16_t)(z->iy+(16)),z->a);
    goto L_12DA;
L_12DA:
    CHK(0x12DAu);
    z->t+=19; /* ld a,(ix+3) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(3))));
    goto L_12DD;
L_12DD:
    CHK(0x12DDu);
    z->t+=8; /* sla a */
    z->a=(uint8_t)(zt_z80_rot(z,4,z->a));
    goto L_12DF;
L_12DF:
    CHK(0x12DFu);
    z->t+=8; /* sla a */
    z->a=(uint8_t)(zt_z80_rot(z,4,z->a));
    goto L_12E1;
L_12E1:
    CHK(0x12E1u);
    z->t+=8; /* sla a */
    z->a=(uint8_t)(zt_z80_rot(z,4,z->a));
    goto L_12E3;
L_12E3:
    CHK(0x12E3u);
    z->t+=8; /* sla a */
    z->a=(uint8_t)(zt_z80_rot(z,4,z->a));
    goto L_12E5;
L_12E5:
    CHK(0x12E5u);
    z->t+=19; /* ld (iy+36),a */
    zt_z80_wr(z,(uint16_t)(z->iy+(36)),z->a);
    goto L_12E8;
L_12E8:
    CHK(0x12E8u);
    z->t+=19; /* ld a,(ix+4) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(4))));
    goto L_12EB;
L_12EB:
    CHK(0x12EBu);
    z->t+=19; /* ld (iy+12),a */
    zt_z80_wr(z,(uint16_t)(z->iy+(12)),z->a);
    goto L_12EE;
L_12EE:
    CHK(0x12EEu);
    z->t+=19; /* ld a,(ix+5) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(5))));
    goto L_12F1;
L_12F1:
    CHK(0x12F1u);
    z->t+=19; /* ld (iy+20),a */
    zt_z80_wr(z,(uint16_t)(z->iy+(20)),z->a);
    goto L_12F4;
L_12F4:
    CHK(0x12F4u);
    z->t+=23; /* set 0,(iy+0) */
    {uint16_t a_=(uint16_t)(z->iy+(0)); uint8_t r_=(uint8_t)(zt_z80_rd(z,a_)|(1u<<0)); zt_z80_wr(z,a_,r_); }
    goto L_12F8;
L_12F8:
    CHK(0x12F8u);
    z->t+=10; /* ret */
    z->pc=zt_z80_pop(z); goto dispatch;
L_12F9:
    CHK(0x12F9u);
    z->t+=14; /* ld iy,$17B1 */
    z->iy=(uint16_t)(0x17B1u);
    goto L_12FD;
L_12FD:
    CHK(0x12FDu);
    z->t+=17; /* call $1845 */
    zt_z80_push(z,0x1300u); goto L_1845;
L_1300:
    CHK(0x1300u);
    z->t+=7; /* cp $FF */
    zt_z80_alu(z,7,0xFFu);
    goto L_1302;
L_1302:
    CHK(0x1302u);
    z->t+=11; /* ret z */
    if((z->f&ZF_Z)){ z->pc=zt_z80_pop(z); goto dispatch; } z->t-=6;
    goto L_1303;
L_1303:
    CHK(0x1303u);
    z->t+=8; /* bit 7,a */
    zt_z80_bit(z,7,z->a);
    goto L_1305;
L_1305:
    CHK(0x1305u);
    z->t+=12; /* jr nz,$1326 */
    if(!(z->f&ZF_Z)) goto L_1326;
    z->t-=5;
    goto L_1307;
L_1307:
    CHK(0x1307u);
    z->t+=7; /* ld a,$C9 */
    z->a=(uint8_t)(0xC9u);
    goto L_1309;
L_1309:
    CHK(0x1309u);
    z->t+=13; /* ld ($02B7),a */
    zt_z80_wr(z,0x02B7u,z->a);
    goto L_130C;
L_130C:
    CHK(0x130Cu);
    z->t+=7; /* ld a,(hl) */
    z->a=(uint8_t)(zt_z80_rd(z,HL));
    goto L_130D;
L_130D:
    CHK(0x130Du);
    z->t+=8; /* bit 5,a */
    zt_z80_bit(z,5,z->a);
    goto L_130F;
L_130F:
    CHK(0x130Fu);
    z->t+=12; /* jr nz,$1326 */
    if(!(z->f&ZF_Z)) goto L_1326;
    z->t-=5;
    goto L_1311;
L_1311:
    CHK(0x1311u);
    z->t+=7; /* and $07 */
    zt_z80_alu(z,4,0x07u);
    goto L_1313;
L_1313:
    CHK(0x1313u);
    z->t+=14; /* ld iy,$4000 */
    z->iy=(uint16_t)(0x4000u);
    goto L_1317;
L_1317:
    CHK(0x1317u);
    z->t+=4; /* ld a,a */
    z->a=(uint8_t)(z->a);
    goto L_1318;
L_1318:
    CHK(0x1318u);
    z->t+=20; /* bit 7,(iy+0) */
    zt_z80_bit(z,7,zt_z80_rd(z,(uint16_t)(z->iy+(0))));
    goto L_131C;
L_131C:
    CHK(0x131Cu);
    z->t+=12; /* jr nz,$1318 */
    if(!(z->f&ZF_Z)) goto L_1318;
    z->t-=5;
    goto L_131E;
L_131E:
    CHK(0x131Eu);
    z->t+=19; /* ld (iy+0),$28 */
    zt_z80_wr(z,(uint16_t)(z->iy+(0)),0x28u);
    goto L_1322;
L_1322:
    CHK(0x1322u);
    z->t+=19; /* ld (iy+1),a */
    zt_z80_wr(z,(uint16_t)(z->iy+(1)),z->a);
    goto L_1325;
L_1325:
    CHK(0x1325u);
    z->t+=7; /* ld a,(hl) */
    z->a=(uint8_t)(zt_z80_rd(z,HL));
    goto L_1326;
L_1326:
    CHK(0x1326u);
    z->t+=17; /* call $165B */
    zt_z80_push(z,0x1329u); goto L_165B;
L_1329:
    CHK(0x1329u);
    z->t+=10; /* ld hl,$17B1 */
    {uint16_t v_=(uint16_t)(0x17B1u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_132C;
L_132C:
    CHK(0x132Cu);
    z->t+=15; /* set 5,(hl) */
    {uint16_t a_=HL; zt_z80_wr(z,a_,(uint8_t)(zt_z80_rd(z,a_)|(1u<<5)));}
    goto L_132E;
L_132E:
    CHK(0x132Eu);
    z->t+=4; /* ld a,c */
    z->a=(uint8_t)(z->c);
    goto L_132F;
L_132F:
    CHK(0x132Fu);
    z->t+=7; /* sub $30 */
    zt_z80_alu(z,2,0x30u);
    goto L_1331;
L_1331:
    CHK(0x1331u);
    z->t+=12; /* jr nc,$1335 */
    if(!(z->f&ZF_C)) goto L_1335;
    z->t-=5;
    goto L_1333;
L_1333:
    CHK(0x1333u);
    z->t+=7; /* add a,$60 */
    zt_z80_alu(z,0,0x60u);
    goto L_1335;
L_1335:
    CHK(0x1335u);
    z->t+=4; /* ld c,a */
    z->c=(uint8_t)(z->a);
    goto L_1336;
L_1336:
    CHK(0x1336u);
    z->t+=7; /* ld b,$00 */
    z->b=(uint8_t)(0x00u);
    goto L_1338;
L_1338:
    CHK(0x1338u);
    z->t+=16; /* ld hl,($0AAE) */
    {uint16_t v_=(uint16_t)(zt_z80_rd16(z,0x0AAEu)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_133B;
L_133B:
    CHK(0x133Bu);
    z->t+=13; /* ld a,($0AB0) */
    z->a=zt_z80_rd(z,0x0AB0u);
    goto L_133E;
L_133E:
    CHK(0x133Eu);
    z->t+=8; /* sla c */
    z->c=(uint8_t)(zt_z80_rot(z,4,z->c));
    goto L_1340;
L_1340:
    CHK(0x1340u);
    z->t+=8; /* rl b */
    z->b=(uint8_t)(zt_z80_rot(z,2,z->b));
    goto L_1342;
L_1342:
    CHK(0x1342u);
    z->t+=8; /* sla c */
    z->c=(uint8_t)(zt_z80_rot(z,4,z->c));
    goto L_1344;
L_1344:
    CHK(0x1344u);
    z->t+=8; /* rl b */
    z->b=(uint8_t)(zt_z80_rot(z,2,z->b));
    goto L_1346;
L_1346:
    CHK(0x1346u);
    z->t+=11; /* add hl,bc */
    {uint16_t v_=(uint16_t)(zt_z80_add16(z,HL,BC)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_1347;
L_1347:
    CHK(0x1347u);
    z->t+=7; /* adc a,$00 */
    zt_z80_alu(z,1,0x00u);
    goto L_1349;
L_1349:
    CHK(0x1349u);
    z->t+=8; /* sla c */
    z->c=(uint8_t)(zt_z80_rot(z,4,z->c));
    goto L_134B;
L_134B:
    CHK(0x134Bu);
    z->t+=8; /* rl b */
    z->b=(uint8_t)(zt_z80_rot(z,2,z->b));
    goto L_134D;
L_134D:
    CHK(0x134Du);
    z->t+=11; /* add hl,bc */
    {uint16_t v_=(uint16_t)(zt_z80_add16(z,HL,BC)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_134E;
L_134E:
    CHK(0x134Eu);
    z->t+=7; /* adc a,$00 */
    zt_z80_alu(z,1,0x00u);
    goto L_1350;
L_1350:
    CHK(0x1350u);
    z->t+=7; /* ld c,$0C */
    z->c=(uint8_t)(0x0Cu);
    goto L_1352;
L_1352:
    CHK(0x1352u);
    z->t+=10; /* ld de,$1423 */
    {uint16_t v_=(uint16_t)(0x1423u); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_1355;
L_1355:
    CHK(0x1355u);
    z->t+=17; /* call $01F9 */
    zt_z80_push(z,0x1358u); goto L_01F9;
L_1358:
    CHK(0x1358u);
    z->t+=20; /* ld bc,($1429) */
    {uint16_t v_=(uint16_t)(zt_z80_rd16(z,0x1429u)); z->b=(uint8_t)(v_>>8); z->c=(uint8_t)v_;}
    goto L_135C;
L_135C:
    CHK(0x135Cu);
    z->t+=4; /* ld a,b */
    z->a=(uint8_t)(z->b);
    goto L_135D;
L_135D:
    CHK(0x135Du);
    z->t+=4; /* or c */
    zt_z80_alu(z,6,z->c);
    goto L_135E;
L_135E:
    CHK(0x135Eu);
    z->t+=12; /* jr nz,$1366 */
    if(!(z->f&ZF_Z)) goto L_1366;
    z->t-=5;
    goto L_1360;
L_1360:
    CHK(0x1360u);
    z->t+=10; /* ld hl,$17B1 */
    {uint16_t v_=(uint16_t)(0x17B1u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_1363;
L_1363:
    CHK(0x1363u);
    z->t+=10; /* ld (hl),$C6 */
    zt_z80_wr(z,HL,(uint8_t)(0xC6u));
    goto L_1365;
L_1365:
    CHK(0x1365u);
    z->t+=10; /* ret */
    z->pc=zt_z80_pop(z); goto dispatch;
L_1366:
    CHK(0x1366u);
    z->t+=16; /* ld hl,($0456) */
    {uint16_t v_=(uint16_t)(zt_z80_rd16(z,0x0456u)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_1369;
L_1369:
    CHK(0x1369u);
    z->t+=6; /* inc hl */
    {uint16_t v_=(uint16_t)(HL+1u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_136A;
L_136A:
    CHK(0x136Au);
    z->t+=7; /* ld a,(hl) */
    z->a=(uint8_t)(zt_z80_rd(z,HL));
    goto L_136B;
L_136B:
    CHK(0x136Bu);
    z->t+=7; /* cp $04 */
    zt_z80_alu(z,7,0x04u);
    goto L_136D;
L_136D:
    CHK(0x136Du);
    z->t+=12; /* jr z,$1379 */
    if((z->f&ZF_Z)) goto L_1379;
    z->t-=5;
    goto L_136F;
L_136F:
    CHK(0x136Fu);
    z->t+=4; /* ld b,a */
    z->b=(uint8_t)(z->a);
    goto L_1370;
L_1370:
    CHK(0x1370u);
    z->t+=13; /* ld a,($1423) */
    z->a=zt_z80_rd(z,0x1423u);
    goto L_1373;
L_1373:
    CHK(0x1373u);
    z->t+=7; /* and $F0 */
    zt_z80_alu(z,4,0xF0u);
    goto L_1375;
L_1375:
    CHK(0x1375u);
    z->t+=4; /* or b */
    zt_z80_alu(z,6,z->b);
    goto L_1376;
L_1376:
    CHK(0x1376u);
    z->t+=13; /* ld ($1423),a */
    zt_z80_wr(z,0x1423u,z->a);
    goto L_1379;
L_1379:
    CHK(0x1379u);
    z->t+=4; /* exx */
    {uint8_t t_=z->b;z->b=z->b_;z->b_=t_;}
    {uint8_t t_=z->c;z->c=z->c_;z->c_=t_;}
    {uint8_t t_=z->d;z->d=z->d_;z->d_=t_;}
    {uint8_t t_=z->e;z->e=z->e_;z->e_=t_;}
    {uint8_t t_=z->h;z->h=z->h_;z->h_=t_;}
    {uint8_t t_=z->l;z->l=z->l_;z->l_=t_;}
    goto L_137A;
L_137A:
    CHK(0x137Au);
    z->t+=7; /* ld e,$00 */
    z->e=(uint8_t)(0x00u);
    goto L_137C;
L_137C:
    CHK(0x137Cu);
    z->t+=10; /* ld (hl),$24 */
    zt_z80_wr(z,HL,(uint8_t)(0x24u));
    goto L_137E;
L_137E:
    CHK(0x137Eu);
    z->t+=6; /* inc hl */
    {uint16_t v_=(uint16_t)(HL+1u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_137F;
L_137F:
    CHK(0x137Fu);
    z->t+=13; /* ld a,($1423) */
    z->a=zt_z80_rd(z,0x1423u);
    goto L_1382;
L_1382:
    CHK(0x1382u);
    z->t+=7; /* and $0F */
    zt_z80_alu(z,4,0x0Fu);
    goto L_1384;
L_1384:
    CHK(0x1384u);
    z->t+=8; /* neg */
    {uint8_t v_=z->a; z->a=0; (void)zt_z80_sub8f(z,v_,0,1);}
    goto L_1386;
L_1386:
    CHK(0x1386u);
    z->t+=8; /* sra a */
    z->a=(uint8_t)(zt_z80_rot(z,5,z->a));
    goto L_1388;
L_1388:
    CHK(0x1388u);
    z->t+=8; /* sra a */
    z->a=(uint8_t)(zt_z80_rot(z,5,z->a));
    goto L_138A;
L_138A:
    CHK(0x138Au);
    z->t+=7; /* ld (hl),a */
    zt_z80_wr(z,HL,(uint8_t)(z->a));
    goto L_138B;
L_138B:
    CHK(0x138Bu);
    z->t+=6; /* dec hl */
    {uint16_t v_=(uint16_t)(HL-1u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_138C;
L_138C:
    CHK(0x138Cu);
    z->t+=10; /* ld (hl),$25 */
    zt_z80_wr(z,HL,(uint8_t)(0x25u));
    goto L_138E;
L_138E:
    CHK(0x138Eu);
    z->t+=6; /* inc hl */
    {uint16_t v_=(uint16_t)(HL+1u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_138F;
L_138F:
    CHK(0x138Fu);
    z->t+=13; /* ld a,($1423) */
    z->a=zt_z80_rd(z,0x1423u);
    goto L_1392;
L_1392:
    CHK(0x1392u);
    z->t+=7; /* and $0F */
    zt_z80_alu(z,4,0x0Fu);
    goto L_1394;
L_1394:
    CHK(0x1394u);
    z->t+=8; /* neg */
    {uint8_t v_=z->a; z->a=0; (void)zt_z80_sub8f(z,v_,0,1);}
    goto L_1396;
L_1396:
    CHK(0x1396u);
    z->t+=7; /* and $03 */
    zt_z80_alu(z,4,0x03u);
    goto L_1398;
L_1398:
    CHK(0x1398u);
    z->t+=7; /* ld (hl),a */
    zt_z80_wr(z,HL,(uint8_t)(z->a));
    goto L_1399;
L_1399:
    CHK(0x1399u);
    z->t+=6; /* dec hl */
    {uint16_t v_=(uint16_t)(HL-1u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_139A;
L_139A:
    CHK(0x139Au);
    z->t+=10; /* ld (hl),$2B */
    zt_z80_wr(z,HL,(uint8_t)(0x2Bu));
    goto L_139C;
L_139C:
    CHK(0x139Cu);
    z->t+=6; /* inc hl */
    {uint16_t v_=(uint16_t)(HL+1u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_139D;
L_139D:
    CHK(0x139Du);
    z->t+=10; /* ld (hl),$80 */
    zt_z80_wr(z,HL,(uint8_t)(0x80u));
    goto L_139F;
L_139F:
    CHK(0x139Fu);
    z->t+=6; /* dec hl */
    {uint16_t v_=(uint16_t)(HL-1u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_13A0;
L_13A0:
    CHK(0x13A0u);
    z->t+=10; /* ld (hl),$27 */
    zt_z80_wr(z,HL,(uint8_t)(0x27u));
    goto L_13A2;
L_13A2:
    CHK(0x13A2u);
    z->t+=6; /* inc hl */
    {uint16_t v_=(uint16_t)(HL+1u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_13A3;
L_13A3:
    CHK(0x13A3u);
    z->t+=7; /* ld (hl),b */
    zt_z80_wr(z,HL,(uint8_t)(z->b));
    goto L_13A4;
L_13A4:
    CHK(0x13A4u);
    z->t+=6; /* dec hl */
    {uint16_t v_=(uint16_t)(HL-1u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_13A5;
L_13A5:
    CHK(0x13A5u);
    z->t+=4; /* exx */
    {uint8_t t_=z->b;z->b=z->b_;z->b_=t_;}
    {uint8_t t_=z->c;z->c=z->c_;z->c_=t_;}
    {uint8_t t_=z->d;z->d=z->d_;z->d_=t_;}
    {uint8_t t_=z->e;z->e=z->e_;z->e_=t_;}
    {uint8_t t_=z->h;z->h=z->h_;z->h_=t_;}
    {uint8_t t_=z->l;z->l=z->l_;z->l_=t_;}
    goto L_13A6;
L_13A6:
    CHK(0x13A6u);
    z->t+=14; /* ld iy,$4002 */
    z->iy=(uint16_t)(0x4002u);
    goto L_13AA;
L_13AA:
    CHK(0x13AAu);
    z->t+=7; /* ld a,$C0 */
    z->a=(uint8_t)(0xC0u);
    goto L_13AC;
L_13AC:
    CHK(0x13ACu);
    z->t+=20; /* bit 7,(iy+0) */
    zt_z80_bit(z,7,zt_z80_rd(z,(uint16_t)(z->iy+(0))));
    goto L_13B0;
L_13B0:
    CHK(0x13B0u);
    z->t+=12; /* jr nz,$13AC */
    if(!(z->f&ZF_Z)) goto L_13AC;
    z->t-=5;
    goto L_13B2;
L_13B2:
    CHK(0x13B2u);
    z->t+=19; /* ld (iy+0),$B6 */
    zt_z80_wr(z,(uint16_t)(z->iy+(0)),0xB6u);
    goto L_13B6;
L_13B6:
    CHK(0x13B6u);
    z->t+=19; /* ld (iy+1),a */
    zt_z80_wr(z,(uint16_t)(z->iy+(1)),z->a);
    goto L_13B9;
L_13B9:
    CHK(0x13B9u);
    z->t+=20; /* ld bc,($0AAE) */
    {uint16_t v_=(uint16_t)(zt_z80_rd16(z,0x0AAEu)); z->b=(uint8_t)(v_>>8); z->c=(uint8_t)v_;}
    goto L_13BD;
L_13BD:
    CHK(0x13BDu);
    z->t+=13; /* ld a,($0AB0) */
    z->a=zt_z80_rd(z,0x0AB0u);
    goto L_13C0;
L_13C0:
    CHK(0x13C0u);
    z->t+=4; /* ld d,a */
    z->d=(uint8_t)(z->a);
    goto L_13C1;
L_13C1:
    CHK(0x13C1u);
    z->t+=16; /* ld hl,($1424) */
    {uint16_t v_=(uint16_t)(zt_z80_rd16(z,0x1424u)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_13C4;
L_13C4:
    CHK(0x13C4u);
    z->t+=13; /* ld a,($1426) */
    z->a=zt_z80_rd(z,0x1426u);
    goto L_13C7;
L_13C7:
    CHK(0x13C7u);
    z->t+=11; /* add hl,bc */
    {uint16_t v_=(uint16_t)(zt_z80_add16(z,HL,BC)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_13C8;
L_13C8:
    CHK(0x13C8u);
    z->t+=4; /* adc a,d */
    zt_z80_alu(z,1,z->d);
    goto L_13C9;
L_13C9:
    CHK(0x13C9u);
    z->t+=20; /* ld bc,($1427) */
    {uint16_t v_=(uint16_t)(zt_z80_rd16(z,0x1427u)); z->b=(uint8_t)(v_>>8); z->c=(uint8_t)v_;}
    goto L_13CD;
L_13CD:
    CHK(0x13CDu);
    z->t+=11; /* add hl,bc */
    {uint16_t v_=(uint16_t)(zt_z80_add16(z,HL,BC)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_13CE;
L_13CE:
    CHK(0x13CEu);
    z->t+=7; /* adc a,$00 */
    zt_z80_alu(z,1,0x00u);
    goto L_13D0;
L_13D0:
    CHK(0x13D0u);
    z->t+=16; /* ld ($02FC),hl */
    zt_z80_wr16(z,0x02FCu,HL);
    goto L_13D3;
L_13D3:
    CHK(0x13D3u);
    z->t+=13; /* ld ($02FE),a */
    zt_z80_wr(z,0x02FEu,z->a);
    goto L_13D6;
L_13D6:
    CHK(0x13D6u);
    z->t+=16; /* ld hl,($1429) */
    {uint16_t v_=(uint16_t)(zt_z80_rd16(z,0x1429u)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_13D9;
L_13D9:
    CHK(0x13D9u);
    z->t+=16; /* ld ($02FF),hl */
    zt_z80_wr16(z,0x02FFu,HL);
    goto L_13DC;
L_13DC:
    CHK(0x13DCu);
    z->t+=7; /* ld a,$00 */
    z->a=(uint8_t)(0x00u);
    goto L_13DE;
L_13DE:
    CHK(0x13DEu);
    z->t+=13; /* ld ($0302),a */
    zt_z80_wr(z,0x0302u,z->a);
    goto L_13E1;
L_13E1:
    CHK(0x13E1u);
    z->t+=13; /* ld ($02FB),a */
    zt_z80_wr(z,0x02FBu,z->a);
    goto L_13E4;
L_13E4:
    CHK(0x13E4u);
    z->t+=13; /* ld a,($1423) */
    z->a=zt_z80_rd(z,0x1423u);
    goto L_13E7;
L_13E7:
    CHK(0x13E7u);
    z->t+=8; /* bit 4,a */
    zt_z80_bit(z,4,z->a);
    goto L_13E9;
L_13E9:
    CHK(0x13E9u);
    z->t+=7; /* ld a,$04 */
    z->a=(uint8_t)(0x04u);
    goto L_13EB;
L_13EB:
    CHK(0x13EBu);
    z->t+=12; /* jr z,$13EE */
    if((z->f&ZF_Z)) goto L_13EE;
    z->t-=5;
    goto L_13ED;
L_13ED:
    CHK(0x13EDu);
    z->t+=4; /* inc a */
    z->a=(uint8_t)(zt_z80_inc8(z,z->a));
    goto L_13EE;
L_13EE:
    CHK(0x13EEu);
    z->t+=13; /* ld ($0301),a */
    zt_z80_wr(z,0x0301u,z->a);
    goto L_13F1;
L_13F1:
    CHK(0x13F1u);
    z->t+=17; /* call $0310 */
    zt_z80_push(z,0x13F4u); goto L_0310;
L_13F4:
    CHK(0x13F4u);
    z->t+=7; /* ld a,$D9 */
    z->a=(uint8_t)(0xD9u);
    goto L_13F6;
L_13F6:
    CHK(0x13F6u);
    z->t+=13; /* ld ($02B7),a */
    zt_z80_wr(z,0x02B7u,z->a);
    goto L_13F9;
L_13F9:
    CHK(0x13F9u);
    z->t+=7; /* ld a,$08 */
    z->a=(uint8_t)(0x08u);
    goto L_13FB;
L_13FB:
    CHK(0x13FBu);
    z->t+=13; /* ld ($02B8),a */
    zt_z80_wr(z,0x02B8u,z->a);
    goto L_13FE;
L_13FE:
    CHK(0x13FEu);
    z->t+=13; /* ld a,($1423) */
    z->a=zt_z80_rd(z,0x1423u);
    goto L_1401;
L_1401:
    CHK(0x1401u);
    z->t+=7; /* and $0F */
    zt_z80_alu(z,4,0x0Fu);
    goto L_1403;
L_1403:
    CHK(0x1403u);
    z->t+=7; /* cp $0A */
    zt_z80_alu(z,7,0x0Au);
    goto L_1405;
L_1405:
    CHK(0x1405u);
    z->t+=7; /* ld a,$00 */
    z->a=(uint8_t)(0x00u);
    goto L_1407;
L_1407:
    CHK(0x1407u);
    z->t+=12; /* jr nc,$140B */
    if(!(z->f&ZF_C)) goto L_140B;
    z->t-=5;
    goto L_1409;
L_1409:
    CHK(0x1409u);
    z->t+=7; /* ld a,$C9 */
    z->a=(uint8_t)(0xC9u);
    goto L_140B;
L_140B:
    CHK(0x140Bu);
    z->t+=13; /* ld ($02CF),a */
    zt_z80_wr(z,0x02CFu,z->a);
    goto L_140E;
L_140E:
    CHK(0x140Eu);
    z->t+=13; /* ld a,($1423) */
    z->a=zt_z80_rd(z,0x1423u);
    goto L_1411;
L_1411:
    CHK(0x1411u);
    z->t+=8; /* bit 7,a */
    zt_z80_bit(z,7,z->a);
    goto L_1413;
L_1413:
    CHK(0x1413u);
    z->t+=10; /* ld hl,$0000 */
    {uint16_t v_=(uint16_t)(0x0000u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_1416;
L_1416:
    CHK(0x1416u);
    z->t+=12; /* jr z,$141F */
    if((z->f&ZF_Z)) goto L_141F;
    z->t-=5;
    goto L_1418;
L_1418:
    CHK(0x1418u);
    z->t+=16; /* ld hl,($02B5) */
    {uint16_t v_=(uint16_t)(zt_z80_rd16(z,0x02B5u)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_141B;
L_141B:
    CHK(0x141Bu);
    z->t+=4; /* exx */
    {uint8_t t_=z->b;z->b=z->b_;z->b_=t_;}
    {uint8_t t_=z->c;z->c=z->c_;z->c_=t_;}
    {uint8_t t_=z->d;z->d=z->d_;z->d_=t_;}
    {uint8_t t_=z->e;z->e=z->e_;z->e_=t_;}
    {uint8_t t_=z->h;z->h=z->h_;z->h_=t_;}
    {uint8_t t_=z->l;z->l=z->l_;z->l_=t_;}
    goto L_141C;
L_141C:
    CHK(0x141Cu);
    z->t+=7; /* ld c,$AA */
    z->c=(uint8_t)(0xAAu);
    goto L_141E;
L_141E:
    CHK(0x141Eu);
    z->t+=4; /* exx */
    {uint8_t t_=z->b;z->b=z->b_;z->b_=t_;}
    {uint8_t t_=z->c;z->c=z->c_;z->c_=t_;}
    {uint8_t t_=z->d;z->d=z->d_;z->d_=t_;}
    {uint8_t t_=z->e;z->e=z->e_;z->e_=t_;}
    {uint8_t t_=z->h;z->h=z->h_;z->h_=t_;}
    {uint8_t t_=z->l;z->l=z->l_;z->l_=t_;}
    goto L_141F;
L_141F:
    CHK(0x141Fu);
    z->t+=16; /* ld ($02C4),hl */
    zt_z80_wr16(z,0x02C4u,HL);
    goto L_1422;
L_1422:
    CHK(0x1422u);
    z->t+=10; /* ret */
    z->pc=zt_z80_pop(z); goto dispatch;
L_1431:
    CHK(0x1431u);
    z->t+=6; /* inc hl */
    {uint16_t v_=(uint16_t)(HL+1u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_1432;
L_1432:
    CHK(0x1432u);
    z->t+=6; /* inc hl */
    {uint16_t v_=(uint16_t)(HL+1u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_1433;
L_1433:
    CHK(0x1433u);
    z->t+=7; /* ld d,(hl) */
    z->d=(uint8_t)(zt_z80_rd(z,HL));
    goto L_1434;
L_1434:
    CHK(0x1434u);
    z->t+=8; /* bit 6,d */
    zt_z80_bit(z,6,z->d);
    goto L_1436;
L_1436:
    CHK(0x1436u);
    z->t+=12; /* jr z,$1441 */
    if((z->f&ZF_Z)) goto L_1441;
    z->t-=5;
    goto L_1438;
L_1438:
    CHK(0x1438u);
    z->t+=14; /* ld iy,$17B8 */
    z->iy=(uint16_t)(0x17B8u);
    goto L_143C;
L_143C:
    CHK(0x143Cu);
    z->t+=17; /* call $1845 */
    zt_z80_push(z,0x143Fu); goto L_1845;
L_143F:
    CHK(0x143Fu);
    z->t+=12; /* jr $1448 */
    goto L_1448;
L_1441:
    CHK(0x1441u);
    z->t+=14; /* ld iy,$1795 */
    z->iy=(uint16_t)(0x1795u);
    goto L_1445;
L_1445:
    CHK(0x1445u);
    z->t+=17; /* call $17E2 */
    zt_z80_push(z,0x1448u); goto L_17E2;
L_1448:
    CHK(0x1448u);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x144Bu); goto L_02B7;
L_144B:
    CHK(0x144Bu);
    z->t+=7; /* cp $FF */
    zt_z80_alu(z,7,0xFFu);
    goto L_144D;
L_144D:
    CHK(0x144Du);
    z->t+=11; /* ret z */
    if((z->f&ZF_Z)){ z->pc=zt_z80_pop(z); goto dispatch; } z->t-=6;
    goto L_144E;
L_144E:
    CHK(0x144Eu);
    z->t+=8; /* bit 7,a */
    zt_z80_bit(z,7,z->a);
    goto L_1450;
L_1450:
    CHK(0x1450u);
    z->t+=12; /* jr nz,$1467 */
    if(!(z->f&ZF_Z)) goto L_1467;
    z->t-=5;
    goto L_1452;
L_1452:
    CHK(0x1452u);
    z->t+=7; /* and $07 */
    zt_z80_alu(z,4,0x07u);
    goto L_1454;
L_1454:
    CHK(0x1454u);
    z->t+=14; /* ld iy,$4000 */
    z->iy=(uint16_t)(0x4000u);
    goto L_1458;
L_1458:
    CHK(0x1458u);
    z->t+=4; /* ld a,a */
    z->a=(uint8_t)(z->a);
    goto L_1459;
L_1459:
    CHK(0x1459u);
    z->t+=20; /* bit 7,(iy+0) */
    zt_z80_bit(z,7,zt_z80_rd(z,(uint16_t)(z->iy+(0))));
    goto L_145D;
L_145D:
    CHK(0x145Du);
    z->t+=12; /* jr nz,$1459 */
    if(!(z->f&ZF_Z)) goto L_1459;
    z->t-=5;
    goto L_145F;
L_145F:
    CHK(0x145Fu);
    z->t+=19; /* ld (iy+0),$28 */
    zt_z80_wr(z,(uint16_t)(z->iy+(0)),0x28u);
    goto L_1463;
L_1463:
    CHK(0x1463u);
    z->t+=19; /* ld (iy+1),a */
    zt_z80_wr(z,(uint16_t)(z->iy+(1)),z->a);
    goto L_1466;
L_1466:
    CHK(0x1466u);
    z->t+=7; /* ld a,(hl) */
    z->a=(uint8_t)(zt_z80_rd(z,HL));
    goto L_1467;
L_1467:
    CHK(0x1467u);
    z->t+=11; /* push de */
    zt_z80_push(z,DE);
    goto L_1468;
L_1468:
    CHK(0x1468u);
    z->t+=17; /* call $165B */
    zt_z80_push(z,0x146Bu); goto L_165B;
L_146B:
    CHK(0x146Bu);
    z->t+=10; /* pop de */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_146C;
L_146C:
    CHK(0x146Cu);
    z->t+=8; /* bit 6,d */
    zt_z80_bit(z,6,z->d);
    goto L_146E;
L_146E:
    CHK(0x146Eu);
    z->t+=12; /* jr nz,$1485 */
    if(!(z->f&ZF_Z)) goto L_1485;
    z->t-=5;
    goto L_1470;
L_1470:
    CHK(0x1470u);
    z->t+=7; /* ld a,$00 */
    z->a=(uint8_t)(0x00u);
    goto L_1472;
L_1472:
    CHK(0x1472u);
    z->t+=4; /* ld e,b */
    z->e=(uint8_t)(z->b);
    goto L_1473;
L_1473:
    CHK(0x1473u);
    z->t+=14; /* ld ix,$0F78 */
    z->ix=(uint16_t)(0x0F78u);
    goto L_1477;
L_1477:
    CHK(0x1477u);
    z->t+=7; /* ld d,$00 */
    z->d=(uint8_t)(0x00u);
    goto L_1479;
L_1479:
    CHK(0x1479u);
    z->t+=15; /* add ix,de */
    z->ix=(uint16_t)(zt_z80_add16(z,z->ix,DE));
    goto L_147B;
L_147B:
    CHK(0x147Bu);
    z->t+=17; /* call $10AA */
    zt_z80_push(z,0x147Eu); goto L_10AA;
L_147E:
    CHK(0x147Eu);
    z->t+=20; /* ld ($142F),de */
    zt_z80_wr16(z,0x142Fu,DE);
    goto L_1482;
L_1482:
    CHK(0x1482u);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x1485u); goto L_02B7;
L_1485:
    CHK(0x1485u);
    z->t+=20; /* ld ix,($0456) */
    z->ix=(uint16_t)(zt_z80_rd16(z,0x0456u));
    goto L_1489;
L_1489:
    CHK(0x1489u);
    z->t+=10; /* inc ix */
    z->ix=(uint16_t)(z->ix+1u);
    goto L_148B;
L_148B:
    CHK(0x148Bu);
    z->t+=13; /* ld a,($1206) */
    z->a=zt_z80_rd(z,0x1206u);
    goto L_148E;
L_148E:
    CHK(0x148Eu);
    z->t+=4; /* ld c,a */
    z->c=(uint8_t)(z->a);
    goto L_148F;
L_148F:
    CHK(0x148Fu);
    z->t+=14; /* ld iy,$4000 */
    z->iy=(uint16_t)(0x4000u);
    goto L_1493;
L_1493:
    CHK(0x1493u);
    z->t+=7; /* cp $02 */
    zt_z80_alu(z,7,0x02u);
    goto L_1495;
L_1495:
    CHK(0x1495u);
    z->t+=12; /* jr nz,$14B5 */
    if(!(z->f&ZF_Z)) goto L_14B5;
    z->t-=5;
    goto L_1497;
L_1497:
    CHK(0x1497u);
    z->t+=19; /* ld a,(ix+1) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(1))));
    goto L_149A;
L_149A:
    CHK(0x149Au);
    z->t+=7; /* or $15 */
    zt_z80_alu(z,6,0x15u);
    goto L_149C;
L_149C:
    CHK(0x149Cu);
    z->t+=4; /* exx */
    {uint8_t t_=z->b;z->b=z->b_;z->b_=t_;}
    {uint8_t t_=z->c;z->c=z->c_;z->c_=t_;}
    {uint8_t t_=z->d;z->d=z->d_;z->d_=t_;}
    {uint8_t t_=z->e;z->e=z->e_;z->e_=t_;}
    {uint8_t t_=z->h;z->h=z->h_;z->h_=t_;}
    {uint8_t t_=z->l;z->l=z->l_;z->l_=t_;}
    goto L_149D;
L_149D:
    CHK(0x149Du);
    z->t+=4; /* ld b,a */
    z->b=(uint8_t)(z->a);
    goto L_149E;
L_149E:
    CHK(0x149Eu);
    z->t+=4; /* exx */
    {uint8_t t_=z->b;z->b=z->b_;z->b_=t_;}
    {uint8_t t_=z->c;z->c=z->c_;z->c_=t_;}
    {uint8_t t_=z->d;z->d=z->d_;z->d_=t_;}
    {uint8_t t_=z->e;z->e=z->e_;z->e_=t_;}
    {uint8_t t_=z->h;z->h=z->h_;z->h_=t_;}
    {uint8_t t_=z->l;z->l=z->l_;z->l_=t_;}
    goto L_149F;
L_149F:
    CHK(0x149Fu);
    z->t+=19; /* ld a,(ix+1) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(1))));
    goto L_14A2;
L_14A2:
    CHK(0x14A2u);
    z->t+=7; /* or $05 */
    zt_z80_alu(z,6,0x05u);
    goto L_14A4;
L_14A4:
    CHK(0x14A4u);
    z->t+=4; /* ld h,a */
    z->h=(uint8_t)(z->a);
    goto L_14A5;
L_14A5:
    CHK(0x14A5u);
    z->t+=7; /* ld l,$27 */
    z->l=(uint8_t)(0x27u);
    goto L_14A7;
L_14A7:
    CHK(0x14A7u);
    z->t+=20; /* bit 7,(iy+0) */
    zt_z80_bit(z,7,zt_z80_rd(z,(uint16_t)(z->iy+(0))));
    goto L_14AB;
L_14AB:
    CHK(0x14ABu);
    z->t+=12; /* jr nz,$14A7 */
    if(!(z->f&ZF_Z)) goto L_14A7;
    z->t-=5;
    goto L_14AD;
L_14AD:
    CHK(0x14ADu);
    z->t+=4; /* ld a,l */
    z->a=(uint8_t)(z->l);
    goto L_14AE;
L_14AE:
    CHK(0x14AEu);
    z->t+=13; /* ld ($4000),a */
    zt_z80_wr(z,0x4000u,z->a);
    goto L_14B1;
L_14B1:
    CHK(0x14B1u);
    z->t+=4; /* ld a,h */
    z->a=(uint8_t)(z->h);
    goto L_14B2;
L_14B2:
    CHK(0x14B2u);
    z->t+=13; /* ld ($4001),a */
    zt_z80_wr(z,0x4001u,z->a);
    goto L_14B5;
L_14B5:
    CHK(0x14B5u);
    z->t+=7; /* ld d,$00 */
    z->d=(uint8_t)(0x00u);
    goto L_14B7;
L_14B7:
    CHK(0x14B7u);
    z->t+=4; /* ld a,c */
    z->a=(uint8_t)(z->c);
    goto L_14B8;
L_14B8:
    CHK(0x14B8u);
    z->t+=7; /* cp $03 */
    zt_z80_alu(z,7,0x03u);
    goto L_14BA;
L_14BA:
    CHK(0x14BAu);
    z->t+=12; /* jr c,$14C0 */
    if((z->f&ZF_C)) goto L_14C0;
    z->t-=5;
    goto L_14BC;
L_14BC:
    CHK(0x14BCu);
    z->t+=7; /* sub $04 */
    zt_z80_alu(z,2,0x04u);
    goto L_14BE;
L_14BE:
    CHK(0x14BEu);
    z->t+=7; /* ld d,$02 */
    z->d=(uint8_t)(0x02u);
    goto L_14C0;
L_14C0:
    CHK(0x14C0u);
    z->t+=4; /* ld e,a */
    z->e=(uint8_t)(z->a);
    goto L_14C1;
L_14C1:
    CHK(0x14C1u);
    z->t+=19; /* ld h,(ix+0) */
    z->h=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(0))));
    goto L_14C4;
L_14C4:
    CHK(0x14C4u);
    z->t+=8; /* bit 3,h */
    zt_z80_bit(z,3,z->h);
    goto L_14C6;
L_14C6:
    CHK(0x14C6u);
    z->t+=12; /* jr z,$14D8 */
    if((z->f&ZF_Z)) goto L_14D8;
    z->t-=5;
    goto L_14C8;
L_14C8:
    CHK(0x14C8u);
    z->t+=7; /* ld l,$22 */
    z->l=(uint8_t)(0x22u);
    goto L_14CA;
L_14CA:
    CHK(0x14CAu);
    z->t+=20; /* bit 7,(iy+0) */
    zt_z80_bit(z,7,zt_z80_rd(z,(uint16_t)(z->iy+(0))));
    goto L_14CE;
L_14CE:
    CHK(0x14CEu);
    z->t+=12; /* jr nz,$14CA */
    if(!(z->f&ZF_Z)) goto L_14CA;
    z->t-=5;
    goto L_14D0;
L_14D0:
    CHK(0x14D0u);
    z->t+=4; /* ld a,l */
    z->a=(uint8_t)(z->l);
    goto L_14D1;
L_14D1:
    CHK(0x14D1u);
    z->t+=13; /* ld ($4000),a */
    zt_z80_wr(z,0x4000u,z->a);
    goto L_14D4;
L_14D4:
    CHK(0x14D4u);
    z->t+=4; /* ld a,h */
    z->a=(uint8_t)(z->h);
    goto L_14D5;
L_14D5:
    CHK(0x14D5u);
    z->t+=13; /* ld ($4001),a */
    zt_z80_wr(z,0x4001u,z->a);
    goto L_14D8;
L_14D8:
    CHK(0x14D8u);
    z->t+=11; /* push bc */
    zt_z80_push(z,BC);
    goto L_14D9;
L_14D9:
    CHK(0x14D9u);
    z->t+=10; /* ld hl,$15C8 */
    {uint16_t v_=(uint16_t)(0x15C8u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_14DC;
L_14DC:
    CHK(0x14DCu);
    z->t+=7; /* ld b,$00 */
    z->b=(uint8_t)(0x00u);
    goto L_14DE;
L_14DE:
    CHK(0x14DEu);
    z->t+=19; /* ld a,(ix+2) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(2))));
    goto L_14E1;
L_14E1:
    CHK(0x14E1u);
    z->t+=7; /* and $07 */
    zt_z80_alu(z,4,0x07u);
    goto L_14E3;
L_14E3:
    CHK(0x14E3u);
    z->t+=4; /* ld c,a */
    z->c=(uint8_t)(z->a);
    goto L_14E4;
L_14E4:
    CHK(0x14E4u);
    z->t+=11; /* add hl,bc */
    {uint16_t v_=(uint16_t)(zt_z80_add16(z,HL,BC)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_14E5;
L_14E5:
    CHK(0x14E5u);
    z->t+=7; /* ld a,(hl) */
    z->a=(uint8_t)(zt_z80_rd(z,HL));
    goto L_14E6;
L_14E6:
    CHK(0x14E6u);
    z->t+=13; /* ld ($15D0),a */
    zt_z80_wr(z,0x15D0u,z->a);
    goto L_14E9;
L_14E9:
    CHK(0x14E9u);
    z->t+=7; /* ld h,$40 */
    z->h=(uint8_t)(0x40u);
    goto L_14EB;
L_14EB:
    CHK(0x14EBu);
    z->t+=10; /* ld bc,$161E */
    {uint16_t v_=(uint16_t)(0x161Eu); z->b=(uint8_t)(v_>>8); z->c=(uint8_t)v_;}
    goto L_14EE;
L_14EE:
    CHK(0x14EEu);
    z->t+=17; /* call $15D2 */
    zt_z80_push(z,0x14F1u); goto L_15D2;
L_14F1:
    CHK(0x14F1u);
    z->t+=20; /* bit 6,(ix+1) */
    zt_z80_bit(z,6,zt_z80_rd(z,(uint16_t)(z->ix+(1))));
    goto L_14F5;
L_14F5:
    CHK(0x14F5u);
    z->t+=12; /* jr nz,$1524 */
    if(!(z->f&ZF_Z)) goto L_1524;
    z->t-=5;
    goto L_14F7;
L_14F7:
    CHK(0x14F7u);
    z->t+=14; /* ld iy,$142F */
    z->iy=(uint16_t)(0x142Fu);
    goto L_14FB;
L_14FB:
    CHK(0x14FBu);
    z->t+=7; /* ld l,$00 */
    z->l=(uint8_t)(0x00u);
    goto L_14FD;
L_14FD:
    CHK(0x14FDu);
    z->t+=7; /* ld a,$A4 */
    z->a=(uint8_t)(0xA4u);
    goto L_14FF;
L_14FF:
    CHK(0x14FFu);
    z->t+=4; /* add a,e */
    zt_z80_alu(z,0,z->e);
    goto L_1500;
L_1500:
    CHK(0x1500u);
    z->t+=4; /* ld b,a */
    z->b=(uint8_t)(z->a);
    goto L_1501;
L_1501:
    CHK(0x1501u);
    z->t+=19; /* ld c,(iy+1) */
    z->c=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->iy+(1))));
    goto L_1504;
L_1504:
    CHK(0x1504u);
    z->t+=7; /* ld a,$80 */
    z->a=(uint8_t)(0x80u);
    goto L_1506;
L_1506:
    CHK(0x1506u);
    z->t+=7; /* and (hl) */
    zt_z80_alu(z,4,zt_z80_rd(z,HL));
    goto L_1507;
L_1507:
    CHK(0x1507u);
    z->t+=10; /* jp m,$1506 */
    if((z->f&ZF_S)) goto L_1506;
    goto L_150A;
L_150A:
    CHK(0x150Au);
    z->t+=4; /* ld l,d */
    z->l=(uint8_t)(z->d);
    goto L_150B;
L_150B:
    CHK(0x150Bu);
    z->t+=7; /* ld (hl),b */
    zt_z80_wr(z,HL,(uint8_t)(z->b));
    goto L_150C;
L_150C:
    CHK(0x150Cu);
    z->t+=4; /* inc l */
    z->l=(uint8_t)(zt_z80_inc8(z,z->l));
    goto L_150D;
L_150D:
    CHK(0x150Du);
    z->t+=7; /* ld (hl),c */
    zt_z80_wr(z,HL,(uint8_t)(z->c));
    goto L_150E;
L_150E:
    CHK(0x150Eu);
    z->t+=7; /* ld l,$00 */
    z->l=(uint8_t)(0x00u);
    goto L_1510;
L_1510:
    CHK(0x1510u);
    z->t+=7; /* ld a,$A0 */
    z->a=(uint8_t)(0xA0u);
    goto L_1512;
L_1512:
    CHK(0x1512u);
    z->t+=4; /* add a,e */
    zt_z80_alu(z,0,z->e);
    goto L_1513;
L_1513:
    CHK(0x1513u);
    z->t+=4; /* ld b,a */
    z->b=(uint8_t)(z->a);
    goto L_1514;
L_1514:
    CHK(0x1514u);
    z->t+=19; /* ld c,(iy+0) */
    z->c=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->iy+(0))));
    goto L_1517;
L_1517:
    CHK(0x1517u);
    z->t+=7; /* ld a,$80 */
    z->a=(uint8_t)(0x80u);
    goto L_1519;
L_1519:
    CHK(0x1519u);
    z->t+=7; /* and (hl) */
    zt_z80_alu(z,4,zt_z80_rd(z,HL));
    goto L_151A;
L_151A:
    CHK(0x151Au);
    z->t+=10; /* jp m,$1519 */
    if((z->f&ZF_S)) goto L_1519;
    goto L_151D;
L_151D:
    CHK(0x151Du);
    z->t+=4; /* ld l,d */
    z->l=(uint8_t)(z->d);
    goto L_151E;
L_151E:
    CHK(0x151Eu);
    z->t+=7; /* ld (hl),b */
    zt_z80_wr(z,HL,(uint8_t)(z->b));
    goto L_151F;
L_151F:
    CHK(0x151Fu);
    z->t+=4; /* inc l */
    z->l=(uint8_t)(zt_z80_inc8(z,z->l));
    goto L_1520;
L_1520:
    CHK(0x1520u);
    z->t+=7; /* ld (hl),c */
    zt_z80_wr(z,HL,(uint8_t)(z->c));
    goto L_1521;
L_1521:
    CHK(0x1521u);
    z->t+=10; /* jp $15A8 */
    goto L_15A8;
L_1524:
    CHK(0x1524u);
    z->t+=14; /* ld iy,$4000 */
    z->iy=(uint16_t)(0x4000u);
    goto L_1528;
L_1528:
    CHK(0x1528u);
    z->t+=19; /* ld a,(ix+28) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(28))));
    goto L_152B;
L_152B:
    CHK(0x152Bu);
    z->t+=20; /* bit 7,(iy+0) */
    zt_z80_bit(z,7,zt_z80_rd(z,(uint16_t)(z->iy+(0))));
    goto L_152F;
L_152F:
    CHK(0x152Fu);
    z->t+=12; /* jr nz,$152B */
    if(!(z->f&ZF_Z)) goto L_152B;
    z->t-=5;
    goto L_1531;
L_1531:
    CHK(0x1531u);
    z->t+=19; /* ld (iy+0),$A6 */
    zt_z80_wr(z,(uint16_t)(z->iy+(0)),0xA6u);
    goto L_1535;
L_1535:
    CHK(0x1535u);
    z->t+=19; /* ld (iy+1),a */
    zt_z80_wr(z,(uint16_t)(z->iy+(1)),z->a);
    goto L_1538;
L_1538:
    CHK(0x1538u);
    z->t+=19; /* ld a,(ix+29) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(29))));
    goto L_153B;
L_153B:
    CHK(0x153Bu);
    z->t+=20; /* bit 7,(iy+0) */
    zt_z80_bit(z,7,zt_z80_rd(z,(uint16_t)(z->iy+(0))));
    goto L_153F;
L_153F:
    CHK(0x153Fu);
    z->t+=12; /* jr nz,$153B */
    if(!(z->f&ZF_Z)) goto L_153B;
    z->t-=5;
    goto L_1541;
L_1541:
    CHK(0x1541u);
    z->t+=19; /* ld (iy+0),$A2 */
    zt_z80_wr(z,(uint16_t)(z->iy+(0)),0xA2u);
    goto L_1545;
L_1545:
    CHK(0x1545u);
    z->t+=19; /* ld (iy+1),a */
    zt_z80_wr(z,(uint16_t)(z->iy+(1)),z->a);
    goto L_1548;
L_1548:
    CHK(0x1548u);
    z->t+=19; /* ld a,(ix+30) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(30))));
    goto L_154B;
L_154B:
    CHK(0x154Bu);
    z->t+=20; /* bit 7,(iy+0) */
    zt_z80_bit(z,7,zt_z80_rd(z,(uint16_t)(z->iy+(0))));
    goto L_154F;
L_154F:
    CHK(0x154Fu);
    z->t+=12; /* jr nz,$154B */
    if(!(z->f&ZF_Z)) goto L_154B;
    z->t-=5;
    goto L_1551;
L_1551:
    CHK(0x1551u);
    z->t+=19; /* ld (iy+0),$AC */
    zt_z80_wr(z,(uint16_t)(z->iy+(0)),0xACu);
    goto L_1555;
L_1555:
    CHK(0x1555u);
    z->t+=19; /* ld (iy+1),a */
    zt_z80_wr(z,(uint16_t)(z->iy+(1)),z->a);
    goto L_1558;
L_1558:
    CHK(0x1558u);
    z->t+=19; /* ld a,(ix+31) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(31))));
    goto L_155B;
L_155B:
    CHK(0x155Bu);
    z->t+=20; /* bit 7,(iy+0) */
    zt_z80_bit(z,7,zt_z80_rd(z,(uint16_t)(z->iy+(0))));
    goto L_155F;
L_155F:
    CHK(0x155Fu);
    z->t+=12; /* jr nz,$155B */
    if(!(z->f&ZF_Z)) goto L_155B;
    z->t-=5;
    goto L_1561;
L_1561:
    CHK(0x1561u);
    z->t+=19; /* ld (iy+0),$A8 */
    zt_z80_wr(z,(uint16_t)(z->iy+(0)),0xA8u);
    goto L_1565;
L_1565:
    CHK(0x1565u);
    z->t+=19; /* ld (iy+1),a */
    zt_z80_wr(z,(uint16_t)(z->iy+(1)),z->a);
    goto L_1568;
L_1568:
    CHK(0x1568u);
    z->t+=19; /* ld a,(ix+32) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(32))));
    goto L_156B;
L_156B:
    CHK(0x156Bu);
    z->t+=20; /* bit 7,(iy+0) */
    zt_z80_bit(z,7,zt_z80_rd(z,(uint16_t)(z->iy+(0))));
    goto L_156F;
L_156F:
    CHK(0x156Fu);
    z->t+=12; /* jr nz,$156B */
    if(!(z->f&ZF_Z)) goto L_156B;
    z->t-=5;
    goto L_1571;
L_1571:
    CHK(0x1571u);
    z->t+=19; /* ld (iy+0),$AD */
    zt_z80_wr(z,(uint16_t)(z->iy+(0)),0xADu);
    goto L_1575;
L_1575:
    CHK(0x1575u);
    z->t+=19; /* ld (iy+1),a */
    zt_z80_wr(z,(uint16_t)(z->iy+(1)),z->a);
    goto L_1578;
L_1578:
    CHK(0x1578u);
    z->t+=19; /* ld a,(ix+33) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(33))));
    goto L_157B;
L_157B:
    CHK(0x157Bu);
    z->t+=20; /* bit 7,(iy+0) */
    zt_z80_bit(z,7,zt_z80_rd(z,(uint16_t)(z->iy+(0))));
    goto L_157F;
L_157F:
    CHK(0x157Fu);
    z->t+=12; /* jr nz,$157B */
    if(!(z->f&ZF_Z)) goto L_157B;
    z->t-=5;
    goto L_1581;
L_1581:
    CHK(0x1581u);
    z->t+=19; /* ld (iy+0),$A9 */
    zt_z80_wr(z,(uint16_t)(z->iy+(0)),0xA9u);
    goto L_1585;
L_1585:
    CHK(0x1585u);
    z->t+=19; /* ld (iy+1),a */
    zt_z80_wr(z,(uint16_t)(z->iy+(1)),z->a);
    goto L_1588;
L_1588:
    CHK(0x1588u);
    z->t+=19; /* ld a,(ix+34) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(34))));
    goto L_158B;
L_158B:
    CHK(0x158Bu);
    z->t+=20; /* bit 7,(iy+0) */
    zt_z80_bit(z,7,zt_z80_rd(z,(uint16_t)(z->iy+(0))));
    goto L_158F;
L_158F:
    CHK(0x158Fu);
    z->t+=12; /* jr nz,$158B */
    if(!(z->f&ZF_Z)) goto L_158B;
    z->t-=5;
    goto L_1591;
L_1591:
    CHK(0x1591u);
    z->t+=19; /* ld (iy+0),$AE */
    zt_z80_wr(z,(uint16_t)(z->iy+(0)),0xAEu);
    goto L_1595;
L_1595:
    CHK(0x1595u);
    z->t+=19; /* ld (iy+1),a */
    zt_z80_wr(z,(uint16_t)(z->iy+(1)),z->a);
    goto L_1598;
L_1598:
    CHK(0x1598u);
    z->t+=19; /* ld a,(ix+35) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(35))));
    goto L_159B;
L_159B:
    CHK(0x159Bu);
    z->t+=20; /* bit 7,(iy+0) */
    zt_z80_bit(z,7,zt_z80_rd(z,(uint16_t)(z->iy+(0))));
    goto L_159F;
L_159F:
    CHK(0x159Fu);
    z->t+=12; /* jr nz,$159B */
    if(!(z->f&ZF_Z)) goto L_159B;
    z->t-=5;
    goto L_15A1;
L_15A1:
    CHK(0x15A1u);
    z->t+=19; /* ld (iy+0),$AA */
    zt_z80_wr(z,(uint16_t)(z->iy+(0)),0xAAu);
    goto L_15A5;
L_15A5:
    CHK(0x15A5u);
    z->t+=19; /* ld (iy+1),a */
    zt_z80_wr(z,(uint16_t)(z->iy+(1)),z->a);
    goto L_15A8;
L_15A8:
    CHK(0x15A8u);
    z->t+=19; /* ld a,(ix+36) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(36))));
    goto L_15AB;
L_15AB:
    CHK(0x15ABu);
    z->t+=8; /* sla a */
    z->a=(uint8_t)(zt_z80_rot(z,4,z->a));
    goto L_15AD;
L_15AD:
    CHK(0x15ADu);
    z->t+=8; /* sla a */
    z->a=(uint8_t)(zt_z80_rot(z,4,z->a));
    goto L_15AF;
L_15AF:
    CHK(0x15AFu);
    z->t+=8; /* sla a */
    z->a=(uint8_t)(zt_z80_rot(z,4,z->a));
    goto L_15B1;
L_15B1:
    CHK(0x15B1u);
    z->t+=8; /* sla a */
    z->a=(uint8_t)(zt_z80_rot(z,4,z->a));
    goto L_15B3;
L_15B3:
    CHK(0x15B3u);
    z->t+=10; /* pop bc */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->b=(uint8_t)(v_>>8); z->c=(uint8_t)v_;}
    goto L_15B4;
L_15B4:
    CHK(0x15B4u);
    z->t+=4; /* or c */
    zt_z80_alu(z,6,z->c);
    goto L_15B5;
L_15B5:
    CHK(0x15B5u);
    z->t+=14; /* ld iy,$4000 */
    z->iy=(uint16_t)(0x4000u);
    goto L_15B9;
L_15B9:
    CHK(0x15B9u);
    z->t+=4; /* ld a,a */
    z->a=(uint8_t)(z->a);
    goto L_15BA;
L_15BA:
    CHK(0x15BAu);
    z->t+=20; /* bit 7,(iy+0) */
    zt_z80_bit(z,7,zt_z80_rd(z,(uint16_t)(z->iy+(0))));
    goto L_15BE;
L_15BE:
    CHK(0x15BEu);
    z->t+=12; /* jr nz,$15BA */
    if(!(z->f&ZF_Z)) goto L_15BA;
    z->t-=5;
    goto L_15C0;
L_15C0:
    CHK(0x15C0u);
    z->t+=19; /* ld (iy+0),$28 */
    zt_z80_wr(z,(uint16_t)(z->iy+(0)),0x28u);
    goto L_15C4;
L_15C4:
    CHK(0x15C4u);
    z->t+=19; /* ld (iy+1),a */
    zt_z80_wr(z,(uint16_t)(z->iy+(1)),z->a);
    goto L_15C7;
L_15C7:
    CHK(0x15C7u);
    z->t+=10; /* ret */
    z->pc=zt_z80_pop(z); goto dispatch;
L_15D2:
    CHK(0x15D2u);
    z->t+=7; /* ld a,(bc) */
    z->a=zt_z80_rd(z,BC);
    goto L_15D3;
L_15D3:
    CHK(0x15D3u);
    z->t+=4; /* or a */
    zt_z80_alu(z,6,z->a);
    goto L_15D4;
L_15D4:
    CHK(0x15D4u);
    z->t+=11; /* ret z */
    if((z->f&ZF_Z)){ z->pc=zt_z80_pop(z); goto dispatch; } z->t-=6;
    goto L_15D5;
L_15D5:
    CHK(0x15D5u);
    z->t+=6; /* inc bc */
    {uint16_t v_=(uint16_t)(BC+1u); z->b=(uint8_t)(v_>>8); z->c=(uint8_t)v_;}
    goto L_15D6;
L_15D6:
    CHK(0x15D6u);
    z->t+=7; /* ld l,$00 */
    z->l=(uint8_t)(0x00u);
    goto L_15D8;
L_15D8:
    CHK(0x15D8u);
    z->t+=12; /* bit 7,(hl) */
    zt_z80_bit(z,7,zt_z80_rd(z,HL));
    goto L_15DA;
L_15DA:
    CHK(0x15DAu);
    z->t+=12; /* jr nz,$15D8 */
    if(!(z->f&ZF_Z)) goto L_15D8;
    z->t-=5;
    goto L_15DC;
L_15DC:
    CHK(0x15DCu);
    z->t+=4; /* ld l,d */
    z->l=(uint8_t)(z->d);
    goto L_15DD;
L_15DD:
    CHK(0x15DDu);
    z->t+=4; /* add a,e */
    zt_z80_alu(z,0,z->e);
    goto L_15DE;
L_15DE:
    CHK(0x15DEu);
    z->t+=7; /* ld (hl),a */
    zt_z80_wr(z,HL,(uint8_t)(z->a));
    goto L_15DF;
L_15DF:
    CHK(0x15DFu);
    z->t+=4; /* inc l */
    z->l=(uint8_t)(zt_z80_inc8(z,z->l));
    goto L_15E0;
L_15E0:
    CHK(0x15E0u);
    z->t+=7; /* ld a,(bc) */
    z->a=zt_z80_rd(z,BC);
    goto L_15E1;
L_15E1:
    CHK(0x15E1u);
    z->t+=4; /* or a */
    zt_z80_alu(z,6,z->a);
    goto L_15E2;
L_15E2:
    CHK(0x15E2u);
    z->t+=10; /* jp z,$1619 */
    if((z->f&ZF_Z)) goto L_1619;
    goto L_15E5;
L_15E5:
    CHK(0x15E5u);
    z->t+=10; /* jp p,$1613 */
    if(!(z->f&ZF_S)) goto L_1613;
    goto L_15E8;
L_15E8:
    CHK(0x15E8u);
    z->t+=7; /* and $7F */
    zt_z80_alu(z,4,0x7Fu);
    goto L_15EA;
L_15EA:
    CHK(0x15EAu);
    z->t+=11; /* push hl */
    zt_z80_push(z,HL);
    goto L_15EB;
L_15EB:
    CHK(0x15EBu);
    z->t+=10; /* ld hl,$15D0 */
    {uint16_t v_=(uint16_t)(0x15D0u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_15EE;
L_15EE:
    CHK(0x15EEu);
    z->t+=15; /* rr (hl) */
    {uint16_t a_=HL; zt_z80_wr(z,a_,zt_z80_rot(z,3,zt_z80_rd(z,a_)));}
    goto L_15F0;
L_15F0:
    CHK(0x15F0u);
    z->t+=10; /* jp nc,$1612 */
    if(!(z->f&ZF_C)) goto L_1612;
    goto L_15F3;
L_15F3:
    CHK(0x15F3u);
    z->t+=11; /* push de */
    zt_z80_push(z,DE);
    goto L_15F4;
L_15F4:
    CHK(0x15F4u);
    z->t+=13; /* ld ($15FB),a */
    zt_z80_wr(z,0x15FBu,z->a);
    goto L_15F7;
L_15F7:
    CHK(0x15F7u);
    z->t+=7; /* ld a,$7F */
    z->a=(uint8_t)(0x7Fu);
    goto L_15F9;
L_15F9:
    CHK(0x15F9u);
    /* displacement byte $15FB is rewritten by the original driver */
    z->t+=19; /* sub (ix+0) */
    zt_z80_alu(z,2,zt_z80_rd(z,(uint16_t)(z->ix+(int8_t)z->ram[0x15FB])));
    goto L_15FC;
L_15FC:
    CHK(0x15FCu);
    z->t+=11; /* push af */
    zt_z80_push(z,AF);
    goto L_15FD;
L_15FD:
    CHK(0x15FDu);
    z->t+=8; /* sla a */
    z->a=(uint8_t)(zt_z80_rot(z,4,z->a));
    goto L_15FF;
L_15FF:
    CHK(0x15FFu);
    z->t+=4; /* ld e,a */
    z->e=(uint8_t)(z->a);
    goto L_1600;
L_1600:
    CHK(0x1600u);
    z->t+=7; /* ld d,$00 */
    z->d=(uint8_t)(0x00u);
    goto L_1602;
L_1602:
    CHK(0x1602u);
    z->t+=13; /* ld a,($1207) */
    z->a=zt_z80_rd(z,0x1207u);
    goto L_1605;
L_1605:
    CHK(0x1605u);
    z->t+=17; /* call $115B */
    zt_z80_push(z,0x1608u); goto L_115B;
L_1608:
    CHK(0x1608u);
    z->t+=10; /* pop af */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->a=(uint8_t)(v_>>8); z->f=(uint8_t)v_;}
    goto L_1609;
L_1609:
    CHK(0x1609u);
    z->t+=4; /* sub h */
    zt_z80_alu(z,2,z->h);
    goto L_160A;
L_160A:
    CHK(0x160Au);
    z->t+=4; /* ld h,a */
    z->h=(uint8_t)(z->a);
    goto L_160B;
L_160B:
    CHK(0x160Bu);
    z->t+=7; /* ld a,$7F */
    z->a=(uint8_t)(0x7Fu);
    goto L_160D;
L_160D:
    CHK(0x160Du);
    z->t+=4; /* sub h */
    zt_z80_alu(z,2,z->h);
    goto L_160E;
L_160E:
    CHK(0x160Eu);
    z->t+=10; /* pop de */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_160F;
L_160F:
    CHK(0x160Fu);
    z->t+=10; /* pop hl */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_1610;
L_1610:
    CHK(0x1610u);
    z->t+=12; /* jr $1619 */
    goto L_1619;
L_1612:
    CHK(0x1612u);
    z->t+=10; /* pop hl */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_1613;
L_1613:
    CHK(0x1613u);
    z->t+=13; /* ld ($1618),a */
    zt_z80_wr(z,0x1618u,z->a);
    goto L_1616;
L_1616:
    CHK(0x1616u);
    /* displacement byte $1618 is rewritten by the original driver */
    z->t+=19; /* ld a,(ix+0) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(int8_t)z->ram[0x1618])));
    goto L_1619;
L_1619:
    CHK(0x1619u);
    z->t+=7; /* ld (hl),a */
    zt_z80_wr(z,HL,(uint8_t)(z->a));
    goto L_161A;
L_161A:
    CHK(0x161Au);
    z->t+=6; /* inc bc */
    {uint16_t v_=(uint16_t)(BC+1u); z->b=(uint8_t)(v_>>8); z->c=(uint8_t)v_;}
    goto L_161B;
L_161B:
    CHK(0x161Bu);
    z->t+=10; /* jp $15D2 */
    goto L_15D2;
L_165B:
    CHK(0x165Bu);
    z->t+=7; /* and $07 */
    zt_z80_alu(z,4,0x07u);
    goto L_165D;
L_165D:
    CHK(0x165Du);
    z->t+=13; /* ld ($1206),a */
    zt_z80_wr(z,0x1206u,z->a);
    goto L_1660;
L_1660:
    CHK(0x1660u);
    z->t+=7; /* ld (hl),a */
    zt_z80_wr(z,HL,(uint8_t)(z->a));
    goto L_1661;
L_1661:
    CHK(0x1661u);
    z->t+=19; /* ld e,(ix+11) */
    z->e=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(11))));
    goto L_1664;
L_1664:
    CHK(0x1664u);
    z->t+=19; /* ld d,(ix+12) */
    z->d=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(12))));
    goto L_1667;
L_1667:
    CHK(0x1667u);
    z->t+=4; /* ld a,d */
    z->a=(uint8_t)(z->d);
    goto L_1668;
L_1668:
    CHK(0x1668u);
    z->t+=4; /* or e */
    zt_z80_alu(z,6,z->e);
    goto L_1669;
L_1669:
    CHK(0x1669u);
    z->t+=12; /* jr z,$166D */
    if((z->f&ZF_Z)) goto L_166D;
    z->t-=5;
    goto L_166B;
L_166B:
    CHK(0x166Bu);
    z->t+=15; /* set 4,(hl) */
    {uint16_t a_=HL; zt_z80_wr(z,a_,(uint8_t)(zt_z80_rd(z,a_)|(1u<<4)));}
    goto L_166D;
L_166D:
    CHK(0x166Du);
    z->t+=20; /* bit 3,(ix+6) */
    zt_z80_bit(z,3,zt_z80_rd(z,(uint16_t)(z->ix+(6))));
    goto L_1671;
L_1671:
    CHK(0x1671u);
    z->t+=12; /* jr z,$1675 */
    if((z->f&ZF_Z)) goto L_1675;
    z->t-=5;
    goto L_1673;
L_1673:
    CHK(0x1673u);
    z->t+=15; /* set 3,(hl) */
    {uint16_t a_=HL; zt_z80_wr(z,a_,(uint8_t)(zt_z80_rd(z,a_)|(1u<<3)));}
    goto L_1675;
L_1675:
    CHK(0x1675u);
    z->t+=6; /* inc hl */
    {uint16_t v_=(uint16_t)(HL+1u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_1676;
L_1676:
    CHK(0x1676u);
    z->t+=19; /* ld a,(ix+28) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(28))));
    goto L_1679;
L_1679:
    CHK(0x1679u);
    z->t+=7; /* ld (hl),a */
    zt_z80_wr(z,HL,(uint8_t)(z->a));
    goto L_167A;
L_167A:
    CHK(0x167Au);
    z->t+=20; /* ld bc,($1204) */
    {uint16_t v_=(uint16_t)(zt_z80_rd16(z,0x1204u)); z->b=(uint8_t)(v_>>8); z->c=(uint8_t)v_;}
    goto L_167E;
L_167E:
    CHK(0x167Eu);
    z->t+=6; /* inc hl */
    {uint16_t v_=(uint16_t)(HL+1u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_167F;
L_167F:
    CHK(0x167Fu);
    z->t+=7; /* ld (hl),c */
    zt_z80_wr(z,HL,(uint8_t)(z->c));
    goto L_1680;
L_1680:
    CHK(0x1680u);
    z->t+=6; /* inc hl */
    {uint16_t v_=(uint16_t)(HL+1u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_1681;
L_1681:
    CHK(0x1681u);
    z->t+=7; /* ld (hl),b */
    zt_z80_wr(z,HL,(uint8_t)(z->b));
    goto L_1682;
L_1682:
    CHK(0x1682u);
    z->t+=6; /* inc hl */
    {uint16_t v_=(uint16_t)(HL+1u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_1683;
L_1683:
    CHK(0x1683u);
    z->t+=7; /* ld (hl),e */
    zt_z80_wr(z,HL,(uint8_t)(z->e));
    goto L_1684;
L_1684:
    CHK(0x1684u);
    z->t+=6; /* inc hl */
    {uint16_t v_=(uint16_t)(HL+1u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_1685;
L_1685:
    CHK(0x1685u);
    z->t+=7; /* ld (hl),d */
    zt_z80_wr(z,HL,(uint8_t)(z->d));
    goto L_1686;
L_1686:
    CHK(0x1686u);
    z->t+=6; /* inc hl */
    {uint16_t v_=(uint16_t)(HL+1u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_1687;
L_1687:
    CHK(0x1687u);
    z->t+=10; /* ld (hl),$FE */
    zt_z80_wr(z,HL,(uint8_t)(0xFEu));
    goto L_1689;
L_1689:
    CHK(0x1689u);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x168Cu); goto L_02B7;
L_168C:
    CHK(0x168Cu);
    z->t+=20; /* bit 6,(ix+6) */
    zt_z80_bit(z,6,zt_z80_rd(z,(uint16_t)(z->ix+(6))));
    goto L_1690;
L_1690:
    CHK(0x1690u);
    z->t+=11; /* ret z */
    if((z->f&ZF_Z)){ z->pc=zt_z80_pop(z); goto dispatch; } z->t-=6;
    goto L_1691;
L_1691:
    CHK(0x1691u);
    z->t+=11; /* push bc */
    zt_z80_push(z,BC);
    goto L_1692;
L_1692:
    CHK(0x1692u);
    z->t+=19; /* ld c,(ix+29) */
    z->c=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(29))));
    goto L_1695;
L_1695:
    CHK(0x1695u);
    z->t+=4; /* ld e,b */
    z->e=(uint8_t)(z->b);
    goto L_1696;
L_1696:
    CHK(0x1696u);
    z->t+=17; /* call $0E2F */
    zt_z80_push(z,0x1699u); goto L_0E2F;
L_1699:
    CHK(0x1699u);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x169Cu); goto L_02B7;
L_169C:
    CHK(0x169Cu);
    z->t+=10; /* pop bc */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->b=(uint8_t)(v_>>8); z->c=(uint8_t)v_;}
    goto L_169D;
L_169D:
    CHK(0x169Du);
    z->t+=10; /* ret */
    z->pc=zt_z80_pop(z); goto dispatch;
L_16A0:
    CHK(0x16A0u);
    z->t+=20; /* ld ($169E),bc */
    zt_z80_wr16(z,0x169Eu,BC);
    goto L_16A4;
L_16A4:
    CHK(0x16A4u);
    z->t+=14; /* ld ix,$1795 */
    z->ix=(uint16_t)(0x1795u);
    goto L_16A8;
L_16A8:
    CHK(0x16A8u);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x16ABu); goto L_02B7;
L_16AB:
    CHK(0x16ABu);
    z->t+=17; /* call $185C */
    zt_z80_push(z,0x16AEu); goto L_185C;
L_16AE:
    CHK(0x16AEu);
    z->t+=7; /* cp $FF */
    zt_z80_alu(z,7,0xFFu);
    goto L_16B0;
L_16B0:
    CHK(0x16B0u);
    z->t+=12; /* jr z,$16D1 */
    if((z->f&ZF_Z)) goto L_16D1;
    z->t-=5;
    goto L_16B2;
L_16B2:
    CHK(0x16B2u);
    z->t+=7; /* and $27 */
    zt_z80_alu(z,4,0x27u);
    goto L_16B4;
L_16B4:
    CHK(0x16B4u);
    z->t+=7; /* cp $26 */
    zt_z80_alu(z,7,0x26u);
    goto L_16B6;
L_16B6:
    CHK(0x16B6u);
    z->t+=12; /* jr z,$16CD */
    if((z->f&ZF_Z)) goto L_16CD;
    z->t-=5;
    goto L_16B8;
L_16B8:
    CHK(0x16B8u);
    z->t+=7; /* and $07 */
    zt_z80_alu(z,4,0x07u);
    goto L_16BA;
L_16BA:
    CHK(0x16BAu);
    z->t+=14; /* ld iy,$4000 */
    z->iy=(uint16_t)(0x4000u);
    goto L_16BE;
L_16BE:
    CHK(0x16BEu);
    z->t+=4; /* ld a,a */
    z->a=(uint8_t)(z->a);
    goto L_16BF;
L_16BF:
    CHK(0x16BFu);
    z->t+=20; /* bit 7,(iy+0) */
    zt_z80_bit(z,7,zt_z80_rd(z,(uint16_t)(z->iy+(0))));
    goto L_16C3;
L_16C3:
    CHK(0x16C3u);
    z->t+=12; /* jr nz,$16BF */
    if(!(z->f&ZF_Z)) goto L_16BF;
    z->t-=5;
    goto L_16C5;
L_16C5:
    CHK(0x16C5u);
    z->t+=19; /* ld (iy+0),$28 */
    zt_z80_wr(z,(uint16_t)(z->iy+(0)),0x28u);
    goto L_16C9;
L_16C9:
    CHK(0x16C9u);
    z->t+=19; /* ld (iy+1),a */
    zt_z80_wr(z,(uint16_t)(z->iy+(1)),z->a);
    goto L_16CC;
L_16CC:
    CHK(0x16CCu);
    z->t+=10; /* ret */
    z->pc=zt_z80_pop(z); goto dispatch;
L_16CD:
    CHK(0x16CDu);
    z->t+=17; /* call $1714 */
    zt_z80_push(z,0x16D0u); goto L_1714;
L_16D0:
    CHK(0x16D0u);
    z->t+=10; /* ret */
    z->pc=zt_z80_pop(z); goto dispatch;
L_16D1:
    CHK(0x16D1u);
    z->t+=20; /* ld bc,($169E) */
    {uint16_t v_=(uint16_t)(zt_z80_rd16(z,0x169Eu)); z->b=(uint8_t)(v_>>8); z->c=(uint8_t)v_;}
    goto L_16D5;
L_16D5:
    CHK(0x16D5u);
    z->t+=14; /* ld ix,$17C0 */
    z->ix=(uint16_t)(0x17C0u);
    goto L_16D9;
L_16D9:
    CHK(0x16D9u);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x16DCu); goto L_02B7;
L_16DC:
    CHK(0x16DCu);
    z->t+=17; /* call $185C */
    zt_z80_push(z,0x16DFu); goto L_185C;
L_16DF:
    CHK(0x16DFu);
    z->t+=7; /* cp $FF */
    zt_z80_alu(z,7,0xFFu);
    goto L_16E1;
L_16E1:
    CHK(0x16E1u);
    z->t+=12; /* jr z,$16F3 */
    if((z->f&ZF_Z)) goto L_16F3;
    z->t-=5;
    goto L_16E3;
L_16E3:
    CHK(0x16E3u);
    z->t+=7; /* and $03 */
    zt_z80_alu(z,4,0x03u);
    goto L_16E5;
L_16E5:
    CHK(0x16E5u);
    z->t+=14; /* ld ix,$0009 */
    z->ix=(uint16_t)(0x0009u);
    goto L_16E9;
L_16E9:
    CHK(0x16E9u);
    z->t+=4; /* ld c,a */
    z->c=(uint8_t)(z->a);
    goto L_16EA;
L_16EA:
    CHK(0x16EAu);
    z->t+=7; /* ld b,$00 */
    z->b=(uint8_t)(0x00u);
    goto L_16EC;
L_16EC:
    CHK(0x16ECu);
    z->t+=15; /* add ix,bc */
    z->ix=(uint16_t)(zt_z80_add16(z,z->ix,BC));
    goto L_16EE;
L_16EE:
    CHK(0x16EEu);
    z->t+=23; /* set 1,(ix+0) */
    {uint16_t a_=(uint16_t)(z->ix+(0)); uint8_t r_=(uint8_t)(zt_z80_rd(z,a_)|(1u<<1)); zt_z80_wr(z,a_,r_); }
    goto L_16F2;
L_16F2:
    CHK(0x16F2u);
    z->t+=10; /* ret */
    z->pc=zt_z80_pop(z); goto dispatch;
L_16F3:
    CHK(0x16F3u);
    z->t+=20; /* ld bc,($169E) */
    {uint16_t v_=(uint16_t)(zt_z80_rd16(z,0x169Eu)); z->b=(uint8_t)(v_>>8); z->c=(uint8_t)v_;}
    goto L_16F7;
L_16F7:
    CHK(0x16F7u);
    z->t+=14; /* ld ix,$17D6 */
    z->ix=(uint16_t)(0x17D6u);
    goto L_16FB;
L_16FB:
    CHK(0x16FBu);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x16FEu); goto L_02B7;
L_16FE:
    CHK(0x16FEu);
    z->t+=17; /* call $185C */
    zt_z80_push(z,0x1701u); goto L_185C;
L_1701:
    CHK(0x1701u);
    z->t+=7; /* cp $FF */
    zt_z80_alu(z,7,0xFFu);
    goto L_1703;
L_1703:
    CHK(0x1703u);
    z->t+=11; /* ret z */
    if((z->f&ZF_Z)){ z->pc=zt_z80_pop(z); goto dispatch; } z->t-=6;
    goto L_1704;
L_1704:
    CHK(0x1704u);
    z->t+=7; /* and $03 */
    zt_z80_alu(z,4,0x03u);
    goto L_1706;
L_1706:
    CHK(0x1706u);
    z->t+=14; /* ld ix,$0009 */
    z->ix=(uint16_t)(0x0009u);
    goto L_170A;
L_170A:
    CHK(0x170Au);
    z->t+=4; /* ld c,a */
    z->c=(uint8_t)(z->a);
    goto L_170B;
L_170B:
    CHK(0x170Bu);
    z->t+=7; /* ld b,$00 */
    z->b=(uint8_t)(0x00u);
    goto L_170D;
L_170D:
    CHK(0x170Du);
    z->t+=15; /* add ix,bc */
    z->ix=(uint16_t)(zt_z80_add16(z,z->ix,BC));
    goto L_170F;
L_170F:
    CHK(0x170Fu);
    z->t+=23; /* set 1,(ix+0) */
    {uint16_t a_=(uint16_t)(z->ix+(0)); uint8_t r_=(uint8_t)(zt_z80_rd(z,a_)|(1u<<1)); zt_z80_wr(z,a_,r_); }
    goto L_1713;
L_1713:
    CHK(0x1713u);
    z->t+=10; /* ret */
    z->pc=zt_z80_pop(z); goto dispatch;
L_1714:
    CHK(0x1714u);
    z->t+=13; /* ld a,($1423) */
    z->a=zt_z80_rd(z,0x1423u);
    goto L_1717;
L_1717:
    CHK(0x1717u);
    z->t+=8; /* bit 5,a */
    zt_z80_bit(z,5,z->a);
    goto L_1719;
L_1719:
    CHK(0x1719u);
    z->t+=12; /* jr nz,$1722 */
    if(!(z->f&ZF_Z)) goto L_1722;
    z->t-=5;
    goto L_171B;
L_171B:
    CHK(0x171Bu);
    z->t+=8; /* bit 4,a */
    zt_z80_bit(z,4,z->a);
    goto L_171D;
L_171D:
    CHK(0x171Du);
    z->t+=11; /* ret z */
    if((z->f&ZF_Z)){ z->pc=zt_z80_pop(z); goto dispatch; } z->t-=6;
    goto L_171E;
L_171E:
    CHK(0x171Eu);
    z->t+=7; /* ld a,$06 */
    z->a=(uint8_t)(0x06u);
    goto L_1720;
L_1720:
    CHK(0x1720u);
    z->t+=12; /* jr $1724 */
    goto L_1724;
L_1722:
    CHK(0x1722u);
    z->t+=7; /* ld a,$07 */
    z->a=(uint8_t)(0x07u);
    goto L_1724;
L_1724:
    CHK(0x1724u);
    z->t+=13; /* ld ($0301),a */
    zt_z80_wr(z,0x0301u,z->a);
    goto L_1727;
L_1727:
    CHK(0x1727u);
    z->t+=10; /* ret */
    z->pc=zt_z80_pop(z); goto dispatch;
L_172A:
    CHK(0x172Au);
    z->t+=17; /* call $08A5 */
    zt_z80_push(z,0x172Du); goto L_08A5;
L_172D:
    CHK(0x172Du);
    z->t+=17; /* call $1153 */
    zt_z80_push(z,0x1730u); goto L_1153;
L_1730:
    CHK(0x1730u);
    z->t+=16; /* ld ($0456),hl */
    zt_z80_wr16(z,0x0456u,HL);
    goto L_1733;
L_1733:
    CHK(0x1733u);
    z->t+=17; /* call $01D1 */
    zt_z80_push(z,0x1736u); goto L_01D1;
L_1736:
    CHK(0x1736u);
    z->t+=19; /* ld (ix+13),a */
    zt_z80_wr(z,(uint16_t)(z->ix+(13)),z->a);
    goto L_1739;
L_1739:
    CHK(0x1739u);
    z->t+=7; /* ld d,$00 */
    z->d=(uint8_t)(0x00u);
    goto L_173B;
L_173B:
    CHK(0x173Bu);
    z->t+=19; /* ld e,(ix+13) */
    z->e=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(13))));
    goto L_173E;
L_173E:
    CHK(0x173Eu);
    z->t+=8; /* sla e */
    z->e=(uint8_t)(zt_z80_rot(z,4,z->e));
    goto L_1740;
L_1740:
    CHK(0x1740u);
    z->t+=8; /* rl d */
    z->d=(uint8_t)(zt_z80_rot(z,2,z->d));
    goto L_1742;
L_1742:
    CHK(0x1742u);
    z->t+=16; /* ld hl,($0AA5) */
    {uint16_t v_=(uint16_t)(zt_z80_rd16(z,0x0AA5u)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_1745;
L_1745:
    CHK(0x1745u);
    z->t+=13; /* ld a,($0AA7) */
    z->a=zt_z80_rd(z,0x0AA7u);
    goto L_1748;
L_1748:
    CHK(0x1748u);
    z->t+=11; /* add hl,de */
    {uint16_t v_=(uint16_t)(zt_z80_add16(z,HL,DE)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_1749;
L_1749:
    CHK(0x1749u);
    z->t+=7; /* adc a,$00 */
    zt_z80_alu(z,1,0x00u);
    goto L_174B;
L_174B:
    CHK(0x174Bu);
    z->t+=7; /* ld c,$02 */
    z->c=(uint8_t)(0x02u);
    goto L_174D;
L_174D:
    CHK(0x174Du);
    z->t+=10; /* ld de,$1728 */
    {uint16_t v_=(uint16_t)(0x1728u); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_1750;
L_1750:
    CHK(0x1750u);
    z->t+=17; /* call $01F9 */
    zt_z80_push(z,0x1753u); goto L_01F9;
L_1753:
    CHK(0x1753u);
    z->t+=20; /* ld de,($1728) */
    {uint16_t v_=(uint16_t)(zt_z80_rd16(z,0x1728u)); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_1757;
L_1757:
    CHK(0x1757u);
    z->t+=16; /* ld hl,($0AA5) */
    {uint16_t v_=(uint16_t)(zt_z80_rd16(z,0x0AA5u)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_175A;
L_175A:
    CHK(0x175Au);
    z->t+=13; /* ld a,($0AA7) */
    z->a=zt_z80_rd(z,0x0AA7u);
    goto L_175D;
L_175D:
    CHK(0x175Du);
    z->t+=11; /* add hl,de */
    {uint16_t v_=(uint16_t)(zt_z80_add16(z,HL,DE)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_175E;
L_175E:
    CHK(0x175Eu);
    z->t+=7; /* adc a,$00 */
    zt_z80_alu(z,1,0x00u);
    goto L_1760;
L_1760:
    CHK(0x1760u);
    z->t+=7; /* ld c,$27 */
    z->c=(uint8_t)(0x27u);
    goto L_1762;
L_1762:
    CHK(0x1762u);
    z->t+=20; /* ld de,($0456) */
    {uint16_t v_=(uint16_t)(zt_z80_rd16(z,0x0456u)); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_1766;
L_1766:
    CHK(0x1766u);
    z->t+=17; /* call $01F9 */
    zt_z80_push(z,0x1769u); goto L_01F9;
L_1769:
    CHK(0x1769u);
    z->t+=10; /* ret */
    z->pc=zt_z80_pop(z); goto dispatch;
L_176A:
    CHK(0x176Au);
    z->t+=4; /* ld b,a */
    z->b=(uint8_t)(z->a);
    goto L_176B;
L_176B:
    CHK(0x176Bu);
    z->t+=7; /* ld c,$10 */
    z->c=(uint8_t)(0x10u);
    goto L_176D;
L_176D:
    CHK(0x176Du);
    z->t+=14; /* ld ix,$1B80 */
    z->ix=(uint16_t)(0x1B80u);
    goto L_1771;
L_1771:
    CHK(0x1771u);
    z->t+=10; /* ld hl,$188A */
    {uint16_t v_=(uint16_t)(0x188Au); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_1774;
L_1774:
    CHK(0x1774u);
    z->t+=16; /* ld ($0456),hl */
    zt_z80_wr16(z,0x0456u,HL);
    goto L_1777;
L_1777:
    CHK(0x1777u);
    z->t+=4; /* ld a,b */
    z->a=(uint8_t)(z->b);
    goto L_1778;
L_1778:
    CHK(0x1778u);
    z->t+=19; /* cp (ix+13) */
    zt_z80_alu(z,7,zt_z80_rd(z,(uint16_t)(z->ix+(13))));
    goto L_177B;
L_177B:
    CHK(0x177Bu);
    z->t+=12; /* jr nz,$1782 */
    if(!(z->f&ZF_Z)) goto L_1782;
    z->t-=5;
    goto L_177D;
L_177D:
    CHK(0x177Du);
    z->t+=11; /* push bc */
    zt_z80_push(z,BC);
    goto L_177E;
L_177E:
    CHK(0x177Eu);
    z->t+=17; /* call $1739 */
    zt_z80_push(z,0x1781u); goto L_1739;
L_1781:
    CHK(0x1781u);
    z->t+=10; /* pop bc */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->b=(uint8_t)(v_>>8); z->c=(uint8_t)v_;}
    goto L_1782;
L_1782:
    CHK(0x1782u);
    z->t+=10; /* ld de,$0020 */
    {uint16_t v_=(uint16_t)(0x0020u); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_1785;
L_1785:
    CHK(0x1785u);
    z->t+=15; /* add ix,de */
    z->ix=(uint16_t)(zt_z80_add16(z,z->ix,DE));
    goto L_1787;
L_1787:
    CHK(0x1787u);
    z->t+=10; /* ld de,$0027 */
    {uint16_t v_=(uint16_t)(0x0027u); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_178A;
L_178A:
    CHK(0x178Au);
    z->t+=16; /* ld hl,($0456) */
    {uint16_t v_=(uint16_t)(zt_z80_rd16(z,0x0456u)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_178D;
L_178D:
    CHK(0x178Du);
    z->t+=11; /* add hl,de */
    {uint16_t v_=(uint16_t)(zt_z80_add16(z,HL,DE)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_178E;
L_178E:
    CHK(0x178Eu);
    z->t+=16; /* ld ($0456),hl */
    zt_z80_wr16(z,0x0456u,HL);
    goto L_1791;
L_1791:
    CHK(0x1791u);
    z->t+=4; /* dec c */
    z->c=(uint8_t)(zt_z80_dec8(z,z->c));
    goto L_1792;
L_1792:
    CHK(0x1792u);
    z->t+=12; /* jr nz,$1777 */
    if(!(z->f&ZF_Z)) goto L_1777;
    z->t-=5;
    goto L_1794;
L_1794:
    CHK(0x1794u);
    z->t+=10; /* ret */
    z->pc=zt_z80_pop(z); goto dispatch;
L_17E2:
    CHK(0x17E2u);
    z->t+=7; /* ld c,$FF */
    z->c=(uint8_t)(0xFFu);
    goto L_17E4;
L_17E4:
    CHK(0x17E4u);
    z->t+=7; /* ld l,$FF */
    z->l=(uint8_t)(0xFFu);
    goto L_17E6;
L_17E6:
    CHK(0x17E6u);
    z->t+=10; /* ld de,$0007 */
    {uint16_t v_=(uint16_t)(0x0007u); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_17E9;
L_17E9:
    CHK(0x17E9u);
    z->t+=19; /* ld h,(ix+6) */
    z->h=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(6))));
    goto L_17EC;
L_17EC:
    CHK(0x17ECu);
    z->t+=12; /* jr $17F0 */
    goto L_17F0;
L_17EE:
    CHK(0x17EEu);
    z->t+=15; /* add iy,de */
    z->iy=(uint16_t)(zt_z80_add16(z,z->iy,DE));
    goto L_17F0;
L_17F0:
    CHK(0x17F0u);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x17F3u); goto L_02B7;
L_17F3:
    CHK(0x17F3u);
    z->t+=19; /* ld a,(iy+0) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->iy+(0))));
    goto L_17F6;
L_17F6:
    CHK(0x17F6u);
    z->t+=7; /* cp $FF */
    zt_z80_alu(z,7,0xFFu);
    goto L_17F8;
L_17F8:
    CHK(0x17F8u);
    z->t+=12; /* jr z,$182B */
    if((z->f&ZF_Z)) goto L_182B;
    z->t-=5;
    goto L_17FA;
L_17FA:
    CHK(0x17FAu);
    z->t+=8; /* bit 5,a */
    zt_z80_bit(z,5,z->a);
    goto L_17FC;
L_17FC:
    CHK(0x17FCu);
    z->t+=12; /* jr nz,$17EE */
    if(!(z->f&ZF_Z)) goto L_17EE;
    z->t-=5;
    goto L_17FE;
L_17FE:
    CHK(0x17FEu);
    z->t+=8; /* bit 7,a */
    zt_z80_bit(z,7,z->a);
    goto L_1800;
L_1800:
    CHK(0x1800u);
    z->t+=12; /* jr nz,$180F */
    if(!(z->f&ZF_Z)) goto L_180F;
    z->t-=5;
    goto L_1802;
L_1802:
    CHK(0x1802u);
    z->t+=19; /* ld a,(iy+1) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->iy+(1))));
    goto L_1805;
L_1805:
    CHK(0x1805u);
    z->t+=4; /* cp c */
    zt_z80_alu(z,7,z->c);
    goto L_1806;
L_1806:
    CHK(0x1806u);
    z->t+=12; /* jr nc,$17EE */
    if(!(z->f&ZF_C)) goto L_17EE;
    z->t-=5;
    goto L_1808;
L_1808:
    CHK(0x1808u);
    z->t+=4; /* ld c,a */
    z->c=(uint8_t)(z->a);
    goto L_1809;
L_1809:
    CHK(0x1809u);
    z->t+=20; /* ld ($17DE),iy */
    zt_z80_wr16(z,0x17DEu,z->iy);
    goto L_180D;
L_180D:
    CHK(0x180Du);
    z->t+=12; /* jr $17EE */
    goto L_17EE;
L_180F:
    CHK(0x180Fu);
    z->t+=19; /* ld a,(iy+3) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->iy+(3))));
    goto L_1812;
L_1812:
    CHK(0x1812u);
    z->t+=4; /* cp b */
    zt_z80_alu(z,7,z->b);
    goto L_1813;
L_1813:
    CHK(0x1813u);
    z->t+=12; /* jr nz,$181E */
    if(!(z->f&ZF_Z)) goto L_181E;
    z->t-=5;
    goto L_1815;
L_1815:
    CHK(0x1815u);
    z->t+=8; /* bit 7,h */
    zt_z80_bit(z,7,z->h);
    goto L_1817;
L_1817:
    CHK(0x1817u);
    z->t+=12; /* jr nz,$181E */
    if(!(z->f&ZF_Z)) goto L_181E;
    z->t-=5;
    goto L_1819;
L_1819:
    CHK(0x1819u);
    z->t+=15; /* push iy */
    zt_z80_push(z,z->iy);
    goto L_181B;
L_181B:
    CHK(0x181Bu);
    z->t+=10; /* pop hl */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_181C;
L_181C:
    CHK(0x181Cu);
    z->t+=7; /* ld a,(hl) */
    z->a=(uint8_t)(zt_z80_rd(z,HL));
    goto L_181D;
L_181D:
    CHK(0x181Du);
    z->t+=10; /* ret */
    z->pc=zt_z80_pop(z); goto dispatch;
L_181E:
    CHK(0x181Eu);
    z->t+=19; /* ld a,(iy+6) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->iy+(6))));
    goto L_1821;
L_1821:
    CHK(0x1821u);
    z->t+=4; /* cp l */
    zt_z80_alu(z,7,z->l);
    goto L_1822;
L_1822:
    CHK(0x1822u);
    z->t+=12; /* jr nc,$17EE */
    if(!(z->f&ZF_C)) goto L_17EE;
    z->t-=5;
    goto L_1824;
L_1824:
    CHK(0x1824u);
    z->t+=4; /* ld l,a */
    z->l=(uint8_t)(z->a);
    goto L_1825;
L_1825:
    CHK(0x1825u);
    z->t+=20; /* ld ($17E0),iy */
    zt_z80_wr16(z,0x17E0u,z->iy);
    goto L_1829;
L_1829:
    CHK(0x1829u);
    z->t+=12; /* jr $17EE */
    goto L_17EE;
L_182B:
    CHK(0x182Bu);
    z->t+=4; /* ld a,l */
    z->a=(uint8_t)(z->l);
    goto L_182C;
L_182C:
    CHK(0x182Cu);
    z->t+=7; /* cp $FF */
    zt_z80_alu(z,7,0xFFu);
    goto L_182E;
L_182E:
    CHK(0x182Eu);
    z->t+=12; /* jr z,$1835 */
    if((z->f&ZF_Z)) goto L_1835;
    z->t-=5;
    goto L_1830;
L_1830:
    CHK(0x1830u);
    z->t+=16; /* ld hl,($17E0) */
    {uint16_t v_=(uint16_t)(zt_z80_rd16(z,0x17E0u)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_1833;
L_1833:
    CHK(0x1833u);
    z->t+=7; /* ld a,(hl) */
    z->a=(uint8_t)(zt_z80_rd(z,HL));
    goto L_1834;
L_1834:
    CHK(0x1834u);
    z->t+=10; /* ret */
    z->pc=zt_z80_pop(z); goto dispatch;
L_1835:
    CHK(0x1835u);
    z->t+=4; /* ld a,c */
    z->a=(uint8_t)(z->c);
    goto L_1836;
L_1836:
    CHK(0x1836u);
    z->t+=19; /* cp (ix+28) */
    zt_z80_alu(z,7,zt_z80_rd(z,(uint16_t)(z->ix+(28))));
    goto L_1839;
L_1839:
    CHK(0x1839u);
    z->t+=12; /* jr z,$1840 */
    if((z->f&ZF_Z)) goto L_1840;
    z->t-=5;
    goto L_183B;
L_183B:
    CHK(0x183Bu);
    z->t+=12; /* jr c,$1840 */
    if((z->f&ZF_C)) goto L_1840;
    z->t-=5;
    goto L_183D;
L_183D:
    CHK(0x183Du);
    z->t+=7; /* ld a,$FF */
    z->a=(uint8_t)(0xFFu);
    goto L_183F;
L_183F:
    CHK(0x183Fu);
    z->t+=10; /* ret */
    z->pc=zt_z80_pop(z); goto dispatch;
L_1840:
    CHK(0x1840u);
    z->t+=16; /* ld hl,($17DE) */
    {uint16_t v_=(uint16_t)(zt_z80_rd16(z,0x17DEu)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_1843;
L_1843:
    CHK(0x1843u);
    z->t+=7; /* ld a,(hl) */
    z->a=(uint8_t)(zt_z80_rd(z,HL));
    goto L_1844;
L_1844:
    CHK(0x1844u);
    z->t+=10; /* ret */
    z->pc=zt_z80_pop(z); goto dispatch;
L_1845:
    CHK(0x1845u);
    z->t+=17; /* call $02B7 */
    zt_z80_push(z,0x1848u); goto L_02B7;
L_1848:
    CHK(0x1848u);
    z->t+=19; /* ld a,(iy+0) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->iy+(0))));
    goto L_184B;
L_184B:
    CHK(0x184Bu);
    z->t+=8; /* bit 7,a */
    zt_z80_bit(z,7,z->a);
    goto L_184D;
L_184D:
    CHK(0x184Du);
    z->t+=12; /* jr z,$1853 */
    if((z->f&ZF_Z)) goto L_1853;
    z->t-=5;
    goto L_184F;
L_184F:
    CHK(0x184Fu);
    z->t+=15; /* push iy */
    zt_z80_push(z,z->iy);
    goto L_1851;
L_1851:
    CHK(0x1851u);
    z->t+=10; /* pop hl */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_1852;
L_1852:
    CHK(0x1852u);
    z->t+=10; /* ret */
    z->pc=zt_z80_pop(z); goto dispatch;
L_1853:
    CHK(0x1853u);
    z->t+=19; /* ld a,(iy+1) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->iy+(1))));
    goto L_1856;
L_1856:
    CHK(0x1856u);
    z->t+=20; /* ld ($17DE),iy */
    zt_z80_wr16(z,0x17DEu,z->iy);
    goto L_185A;
L_185A:
    CHK(0x185Au);
    z->t+=12; /* jr $1836 */
    goto L_1836;
L_185C:
    CHK(0x185Cu);
    z->t+=10; /* ld de,$0007 */
    {uint16_t v_=(uint16_t)(0x0007u); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_185F;
L_185F:
    CHK(0x185Fu);
    z->t+=12; /* jr $1863 */
    goto L_1863;
L_1861:
    CHK(0x1861u);
    z->t+=15; /* add ix,de */
    z->ix=(uint16_t)(zt_z80_add16(z,z->ix,DE));
    goto L_1863;
L_1863:
    CHK(0x1863u);
    z->t+=19; /* ld a,(ix+0) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(0))));
    goto L_1866;
L_1866:
    CHK(0x1866u);
    z->t+=4; /* ld h,a */
    z->h=(uint8_t)(z->a);
    goto L_1867;
L_1867:
    CHK(0x1867u);
    z->t+=7; /* cp $FF */
    zt_z80_alu(z,7,0xFFu);
    goto L_1869;
L_1869:
    CHK(0x1869u);
    z->t+=11; /* ret z */
    if((z->f&ZF_Z)){ z->pc=zt_z80_pop(z); goto dispatch; } z->t-=6;
    goto L_186A;
L_186A:
    CHK(0x186Au);
    z->t+=8; /* bit 7,a */
    zt_z80_bit(z,7,z->a);
    goto L_186C;
L_186C:
    CHK(0x186Cu);
    z->t+=12; /* jr nz,$1861 */
    if(!(z->f&ZF_Z)) goto L_1861;
    z->t-=5;
    goto L_186E;
L_186E:
    CHK(0x186Eu);
    z->t+=19; /* ld a,(ix+2) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(2))));
    goto L_1871;
L_1871:
    CHK(0x1871u);
    z->t+=4; /* cp c */
    zt_z80_alu(z,7,z->c);
    goto L_1872;
L_1872:
    CHK(0x1872u);
    z->t+=12; /* jr nz,$1861 */
    if(!(z->f&ZF_Z)) goto L_1861;
    z->t-=5;
    goto L_1874;
L_1874:
    CHK(0x1874u);
    z->t+=19; /* ld a,(ix+3) */
    z->a=(uint8_t)(zt_z80_rd(z,(uint16_t)(z->ix+(3))));
    goto L_1877;
L_1877:
    CHK(0x1877u);
    z->t+=4; /* cp b */
    zt_z80_alu(z,7,z->b);
    goto L_1878;
L_1878:
    CHK(0x1878u);
    z->t+=12; /* jr nz,$1861 */
    if(!(z->f&ZF_Z)) goto L_1861;
    z->t-=5;
    goto L_187A;
L_187A:
    CHK(0x187Au);
    z->t+=4; /* ld a,h */
    z->a=(uint8_t)(z->h);
    goto L_187B;
L_187B:
    CHK(0x187Bu);
    z->t+=7; /* and $27 */
    zt_z80_alu(z,4,0x27u);
    goto L_187D;
L_187D:
    CHK(0x187Du);
    z->t+=7; /* cp $26 */
    zt_z80_alu(z,7,0x26u);
    goto L_187F;
L_187F:
    CHK(0x187Fu);
    z->t+=12; /* jr z,$1888 */
    if((z->f&ZF_Z)) goto L_1888;
    z->t-=5;
    goto L_1881;
L_1881:
    CHK(0x1881u);
    z->t+=7; /* and $27 */
    zt_z80_alu(z,4,0x27u);
    goto L_1883;
L_1883:
    CHK(0x1883u);
    z->t+=7; /* or $C0 */
    zt_z80_alu(z,6,0xC0u);
    goto L_1885;
L_1885:
    CHK(0x1885u);
    z->t+=19; /* ld (ix+0),a */
    zt_z80_wr(z,(uint16_t)(z->ix+(0)),z->a);
    goto L_1888;
L_1888:
    CHK(0x1888u);
    z->t+=4; /* ld a,h */
    z->a=(uint8_t)(z->h);
    goto L_1889;
L_1889:
    CHK(0x1889u);
    z->t+=10; /* ret */
    z->pc=zt_z80_pop(z); goto dispatch;
}
int zt_z80_is_driver(const uint8_t *ram, const uint8_t *rom, uint32_t rom_len) {
    static const uint16_t ranges[][2] = {
        {0x0000,0x003E},
        {0x0041,0x01F7},
        {0x01F9,0x02B3},
        {0x02B9,0x02C4},
        {0x02C6,0x02CF},
        {0x02D0,0x02FB},
        {0x0303,0x0454},
        {0x0458,0x08BE},
        {0x08C3,0x0AA5},
        {0x0AB1,0x0BBD},
        {0x0BDF,0x0CFA},
        {0x0CFB,0x0EAD},
        {0x0ECA,0x0F77},
        {0x0FC8,0x10A8},
        {0x10AA,0x116A},
        {0x1208,0x1423},
        {0x1431,0x15C8},
        {0x15D2,0x15FB},
        {0x15FC,0x1618},
        {0x1619,0x161E},
        {0x165B,0x169E},
        {0x16A0,0x1728},
        {0x172A,0x1795},
        {0x17E2,0x188A},
    };
    if(rom_len < 0x5A804u) return 0;
    for(unsigned i=0;i<sizeof ranges/sizeof ranges[0];i++)
        for(unsigned a=ranges[i][0];a<ranges[i][1];a++) if(ram[a]!=rom[0x58F78u+a]) return 0;
    return 1;
}
/* ---- original Z80 program "stub": ROM $0002C4..$0002E9, 25 instruction addresses ---- */
void zt_z80_run_stub(ZTZ80 *z) {
dispatch:
    switch(z->pc) {
    case 0x0000: goto L_0000;
    case 0x0001: goto L_0001;
    case 0x0004: goto L_0004;
    case 0x0007: goto L_0007;
    case 0x000A: goto L_000A;
    case 0x000B: goto L_000B;
    case 0x000C: goto L_000C;
    case 0x000E: goto L_000E;
    case 0x0010: goto L_0010;
    case 0x0012: goto L_0012;
    case 0x0014: goto L_0014;
    case 0x0016: goto L_0016;
    case 0x0017: goto L_0017;
    case 0x0018: goto L_0018;
    case 0x0019: goto L_0019;
    case 0x001A: goto L_001A;
    case 0x001B: goto L_001B;
    case 0x001C: goto L_001C;
    case 0x001D: goto L_001D;
    case 0x001E: goto L_001E;
    case 0x001F: goto L_001F;
    case 0x0020: goto L_0020;
    case 0x0021: goto L_0021;
    case 0x0023: goto L_0023;
    case 0x0025: goto L_0025;
    default: z->fault=1; z->fault_pc=z->pc; z->fault_info=0xD15u; return;
    }
L_0000:
    CHK(0x0000u);
    z->t+=4; /* xor a */
    zt_z80_alu(z,5,z->a);
    goto L_0001;
L_0001:
    CHK(0x0001u);
    z->t+=10; /* ld bc,$1FD9 */
    {uint16_t v_=(uint16_t)(0x1FD9u); z->b=(uint8_t)(v_>>8); z->c=(uint8_t)v_;}
    goto L_0004;
L_0004:
    CHK(0x0004u);
    z->t+=10; /* ld de,$0027 */
    {uint16_t v_=(uint16_t)(0x0027u); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_0007;
L_0007:
    CHK(0x0007u);
    z->t+=10; /* ld hl,$0026 */
    {uint16_t v_=(uint16_t)(0x0026u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_000A;
L_000A:
    CHK(0x000Au);
    z->t+=6; /* ld sp,hl */
    z->sp=HL;
    goto L_000B;
L_000B:
    CHK(0x000Bu);
    z->t+=7; /* ld (hl),a */
    zt_z80_wr(z,HL,(uint8_t)(z->a));
    goto L_000C;
L_000C:
    CHK(0x000Cu);
    z->t+=21; /* ldir */
    { uint8_t v_=zt_z80_rd(z,HL); zt_z80_wr(z,DE,v_); {uint16_t v_=(uint16_t)(HL+1u); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;} {uint16_t v_=(uint16_t)(DE+1u); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;} {uint16_t v_=(uint16_t)(BC-1u); z->b=(uint8_t)(v_>>8); z->c=(uint8_t)v_;}
      {unsigned n_=(unsigned)v_+z->a; z->f=(uint8_t)((z->f&(ZF_S|ZF_Z|ZF_C))|(BC?ZF_P:0u)|(n_&ZF_X)|((n_<<4)&ZF_Y));} }
    if(BC){ goto L_000C; } z->t-=5;
    goto L_000E;
L_000E:
    CHK(0x000Eu);
    z->t+=14; /* pop ix */
    z->ix=(uint16_t)(zt_z80_pop(z));
    goto L_0010;
L_0010:
    CHK(0x0010u);
    z->t+=14; /* pop iy */
    z->iy=(uint16_t)(zt_z80_pop(z));
    goto L_0012;
L_0012:
    CHK(0x0012u);
    z->t+=9; /* ld i,a */
    z->i=z->a;
    goto L_0014;
L_0014:
    CHK(0x0014u);
    z->t+=9; /* ld r,a */
    z->r=z->a;
    goto L_0016;
L_0016:
    CHK(0x0016u);
    z->t+=10; /* pop de */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_0017;
L_0017:
    CHK(0x0017u);
    z->t+=10; /* pop hl */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_0018;
L_0018:
    CHK(0x0018u);
    z->t+=10; /* pop af */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->a=(uint8_t)(v_>>8); z->f=(uint8_t)v_;}
    goto L_0019;
L_0019:
    CHK(0x0019u);
    z->t+=4; /* ex af,af' */
    {uint8_t t_=z->a;z->a=z->a_;z->a_=t_; t_=z->f;z->f=z->f_;z->f_=t_;}
    goto L_001A;
L_001A:
    CHK(0x001Au);
    z->t+=4; /* exx */
    {uint8_t t_=z->b;z->b=z->b_;z->b_=t_;}
    {uint8_t t_=z->c;z->c=z->c_;z->c_=t_;}
    {uint8_t t_=z->d;z->d=z->d_;z->d_=t_;}
    {uint8_t t_=z->e;z->e=z->e_;z->e_=t_;}
    {uint8_t t_=z->h;z->h=z->h_;z->h_=t_;}
    {uint8_t t_=z->l;z->l=z->l_;z->l_=t_;}
    goto L_001B;
L_001B:
    CHK(0x001Bu);
    z->t+=10; /* pop bc */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->b=(uint8_t)(v_>>8); z->c=(uint8_t)v_;}
    goto L_001C;
L_001C:
    CHK(0x001Cu);
    z->t+=10; /* pop de */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->d=(uint8_t)(v_>>8); z->e=(uint8_t)v_;}
    goto L_001D;
L_001D:
    CHK(0x001Du);
    z->t+=10; /* pop hl */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->h=(uint8_t)(v_>>8); z->l=(uint8_t)v_;}
    goto L_001E;
L_001E:
    CHK(0x001Eu);
    z->t+=10; /* pop af */
    {uint16_t v_=(uint16_t)(zt_z80_pop(z)); z->a=(uint8_t)(v_>>8); z->f=(uint8_t)v_;}
    goto L_001F;
L_001F:
    CHK(0x001Fu);
    z->t+=6; /* ld sp,hl */
    z->sp=HL;
    goto L_0020;
L_0020:
    CHK(0x0020u);
    z->t+=4; /* di */
    z->iff1=z->iff2=0;
    goto L_0021;
L_0021:
    CHK(0x0021u);
    z->t+=8; /* im 1 */
    z->im=1;
    goto L_0023;
L_0023:
    CHK(0x0023u);
    z->t+=10; /* ld (hl),$E9 */
    zt_z80_wr(z,HL,(uint8_t)(0xE9u));
    goto L_0025;
L_0025:
    CHK(0x0025u);
    z->t+=4; /* jp (hl) */
    z->pc=HL; goto dispatch;
L_0038: /* this program never enables the INT; reaching here is a fault */
    z->fault=1; z->fault_pc=0x0038; z->fault_info=0x1E7; return;
}
int zt_z80_is_stub(const uint8_t *ram, const uint8_t *rom, uint32_t rom_len) {
    static const uint16_t ranges[][2] = {
        {0x0000,0x0026},
    };
    if(rom_len < 0x2EAu) return 0;
    for(unsigned i=0;i<sizeof ranges/sizeof ranges[0];i++)
        for(unsigned a=ranges[i][0];a<ranges[i][1];a++) if(ram[a]!=rom[0x2C4u+a]) return 0;
    return 1;
}
