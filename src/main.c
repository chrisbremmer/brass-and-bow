/* Brass and Bow
 * A nine-leap clockwork duet for Game Boy Color.
 * Original pixels, choreography and music.
 */
#include <gb/gb.h>
#include <gb/cgb.h>
#include <stdint.h>

#define INK RGB(3,2,7)
#define SNOW RGB(31,30,26)
#define GOLD RGB(31,24,8)
#define ROSE RGB(31,8,13)
#define ICE RGB(9,27,31)
#define MINT RGB(9,31,19)
#define PLUM RGB(11,8,17)
static const uint16_t bg[] = {
    INK,PLUM,GOLD,SNOW,
    INK,RGB(15,3,10),ROSE,RGB(31,23,23),
    INK,RGB(5,11,19),ICE,SNOW,
    INK,RGB(3,11,11),MINT,SNOW,
    RGB(5,5,14),RGB(8,8,19),RGB(13,14,24),RGB(26,25,30),
    RGB(8,2,9),RGB(15,2,9),RGB(24,4,11),RGB(31,15,11),
    RGB(9,4,9),RGB(18,8,9),RGB(27,15,7),GOLD,
    INK,RGB(9,6,13),RGB(17,12,19),RGB(22,19,24)
};
static const uint16_t fg[] = {
    0,INK,RGB(31,14,6),RGB(31,29,18),
    0,INK,RGB(5,20,28),RGB(24,31,31),
    0,INK,GOLD,SNOW,
    0,INK,MINT,SNOW,
    0,INK,ROSE,SNOW
};
static const uint8_t letters[][7] = {
    {14,17,17,31,17,17,17},{30,17,17,30,17,17,30},
    {15,16,16,16,16,16,15},{30,17,17,17,17,17,30},
    {31,16,16,30,16,16,31},{31,16,16,30,16,16,16},
    {15,16,16,23,17,17,15},{17,17,17,31,17,17,17},
    {14,4,4,4,4,4,14},{7,2,2,2,2,18,12},
    {17,18,20,24,20,18,17},{16,16,16,16,16,16,31},
    {17,27,21,21,17,17,17},{17,25,25,21,19,19,17},
    {14,17,17,17,17,17,14},{30,17,17,30,16,16,16},
    {14,17,17,17,21,18,13},{30,17,17,30,20,18,17},
    {15,16,16,14,1,1,30},{31,4,4,4,4,4,4},
    {17,17,17,17,17,17,14},{17,17,17,17,17,10,4},
    {17,17,17,21,21,21,10},{17,17,10,4,10,17,17},
    {17,17,10,4,4,4,4},{31,1,2,4,8,16,31},
    {14,17,19,21,25,17,14},{4,12,4,4,4,4,14},
    {14,17,1,6,8,16,31},{30,1,1,14,1,1,30},
    {2,6,10,18,31,2,2},{31,16,30,1,1,17,14},
    {14,16,16,30,17,17,14},{31,1,2,4,8,8,8},
    {14,17,17,14,17,17,14},{14,17,17,15,1,1,14},
    {12,18,20,8,21,18,13},{4,4,4,4,4,0,4},
    {0,1,1,2,4,8,16},{0,4,14,31,14,4,0},
    {0,0,0,0,0,0,0}
};
#define SPACE 0
#define HEART 42
#define STAR 43
#define CROSS 44
#define RAIL 45
#define STOP 46
#define BAR 47
#define EMPTY 48
#define DOT 49
#define FOLD 50
#define CORD 51
#define DROP 52
#define TIE 53
#define VELVET 54
#define SKY 55
#define HAZE 56
#define TOWER 57
#define FLOOR 58
#define LAMP 59
#define SHADE 60
#define EDGE 61
#define GLEAM 62
#define ARROW 63
#define BIG 64
static const char pattern[][65] = {
    "02200220" "23322332" "23222222" "22222222" "02222220" "00222200" "00022000" "00000000",
    "00020000" "00020000" "00232000" "22333220" "02232200" "00222000" "02000200" "00000000",
    "00000000" "22000220" "02202200" "00222000" "00222000" "02202200" "22000220" "00000000",
    "00000000" "00000000" "00000000" "11111111" "11111111" "00000000" "00000000" "00000000",
    "22222222" "20000002" "20000002" "20000002" "20000002" "20000002" "20000002" "22222222",
    "00000000" "00000000" "22222220" "33333320" "22222220" "22222220" "00000000" "00000000",
    "00000000" "00000000" "11111110" "11111110" "11111110" "11111110" "00000000" "00000000",
    "00000000" "00000000" "00011000" "11222211" "11222211" "00011000" "00000000" "00000000",
    "12221112" "12221112" "12221122" "11221122" "11221122" "11211222" "01111222" "00111221",
    "11112222" "01112221" "00112210" "20011100" "32000002" "23222223" "02233320" "00022200",
    "00010000" "00010000" "00010000" "00121000" "01232100" "00121000" "00010000" "00000000",
    "11221122" "11111221" "22333322" "33322233" "22233322" "10011221" "11011222" "21011222",
    "22101221" "22101221" "22101221" "22101221" "22101221" "22101221" "22101221" "22101221",
    "00000000" "00000000" "00000000" "00000000" "00000000" "00000000" "00000000" "00000000",
    "11111111" "11111111" "11111111" "11111111" "11111111" "11111111" "11111111" "11111111",
    "11111111" "11000111" "11000111" "00000011" "00202011" "00000000" "00202000" "00000000",
    "33333333" "22222222" "11111111" "21111112" "21111112" "22222222" "00000000" "11111111",
    "33333333" "22222222" "11000011" "10233201" "10233201" "11022011" "00000000" "11111111",
    "00000000" "00000000" "00000000" "00000000" "00000000" "00000000" "00000000" "00000000",
    "11222100" "11221000" "12221000" "12210000" "12210000" "12210000" "22100000" "22100000",
    "00000000" "00010000" "00020000" "01232100" "00020000" "00010000" "00000000" "00000000",
    "00000000" "00002000" "00002200" "22222220" "22222220" "00002200" "00002000" "00000000"
};
/* Paired 8x16 sprite tiles. Each dancer shares the mask and
 * silhouette but the waistcoat and tutu have different poses. */
static const char face[][33] = {
    "       ##             ##        ",
    "      #++#           #++#       ",
    "      #........##.......#       ",
    "      #+.++..++..++..+.+#       ",
    "      #++....++..++....+#       ",
    "     #++................+#      ",
    "     #+..................#      ",
    "     #+....##.......##...#      ",
    "     #.....##.......##...#      ",
    "     #.....##.......##...#      ",
    "    ##..++....#..#.....++##     ",
    "      #........##.......#       ",
    "     ###...............###      ",
    "        ##...........##         ",
    "          ###########           ",
    "          #++#..#++#            "
};
static const char body[][33] = {
    "  ##     ##+++##+++#            ",
    " #..#   #..#++##++#.#           ",
    " #..#  #....##..##...##         ",
    " #..# #..##++.##.++##..#        ",
    " #..# ### #++.++.++# #..#       ",
    " #..#     #++.##.++#  ##        ",
    " #..#     #++.++.++#            ",
    "  #..#   #++++..++++#           ",
    "   #..###++##++++##++#          ",
    "    #....##..####..##           ",
    "     #####...#  #...#           ",
    "         #..#    #..#           ",
    "         #..#    #..#           ",
    "        #+++#    #+++#          ",
    "        #+++#    #+++#          ",
    "        #####    #####          "
};
static const char jump[][33] = {
    "     ##  ##+++##+++##    ##     ",
    "    #..##..#++##++#..####..#    ",
    "    #.......##..##.........#    ",
    "     ######++.##.++########     ",
    "  ##      #++.++.++#            ",
    " #..#     #++.##.++#            ",
    " #..#    #+++.++.+++#           ",
    " #...####+++++..+++++#          ",
    "  #....#+++##++++##+++#   ##    ",
    "   #######...####..#######+#    ",
    "     #++....#    #.......++#    ",
    "     #++####      ##########    ",
    "     #..#                       ",
    "     #++#                       ",
    "      #++#                      ",
    "       ##                       "
};
static const char salute[][33] = {
    "    #..# ##+++##+++##    #..#   ",
    "    #..##..#++##++#..#  #..#    ",
    "     #......##..##....##..#     ",
    "      #####+.##.+++##....#      ",
    "  ##      #++.++.++# ####       ",
    " #..#    #+++.##.+++#           ",
    " #..#   #++++.++.++++#          ",
    " #...###++++++..++++++#         ",
    "  #...#++##++####++##++#        ",
    "   #####...##....##..##         ",
    "       ##...#..##....#          ",
    "         #..##....###           ",
    "          #....###              ",
    "          #+++#                 ",
    "          #+++#                 ",
    "          #####                 "
};
static const char key[][9] = {
    " ##  ## ","#..##..#","#.+##+.#"," ++##++ ",
    "   ++   ","  #..#  ","  #++#  ","   ##   "
};
static const char diamond[][9] = {
    "   ##   ","  #..#  "," #.++.# ","#.++++.#",
    "#.++++.#"," #.++.# ","  #..#  ","   ##   "
};
static uint8_t tile[16];
static void row(uint8_t y,const char *p) {
    uint8_t i,a=0,b=0,v;
    for(i=0;i<8;i++) {
        v=*p++;
        if(v==' ') v=0;
        else if(v=='#') v=1;
        else if(v=='+') v=2;
        else if(v=='.') v=3;
        else v-='0';
        a=(a<<1)|(v&1);
        b=(b<<1)|(v>>1);
    }
    tile[2*y]=a;
    tile[2*y+1]=b;
}
static void make_actor(uint8_t first,const char art[][33],uint8_t grin) {
    uint8_t t,y,i;
    const char *p;
    for(t=0;t<8;t++) {
        for(y=0;y<8;y++) {
            i=y+8*(t&1);
            p=art[i];
            if(grin && i>=7 && i<10) {
                if(i==7) p="     #+....##.......##...#      ";
                if(i==8) p="     #....#..#.....#..#..#      ";
                if(i==9) p="     #...................#      ";
            }
            row(y,p+4*(t&6));
        }
        set_sprite_data(first+t,1,tile);
    }
}
static void make_art(void) {
    uint8_t n,i,v;
    for(n=0;n<41;n++) {
        for(i=0;i<8;i++) {
            v=i<7 ? letters[n][i]<<2 : 0;
            tile[2*i]=v;
            tile[2*i+1]=v;
        }
        set_bkg_data(n+1,1,tile);
        if(n<26 || n==36 || n==37) {
            for(i=0;i<16;i++) {
                v=i<14 ? letters[n][i>>1]<<2 : 0;
                tile[2*(i&7)]=i<7 ? v : 0;
                tile[2*(i&7)+1]=v;
                if((i&7)==7) set_bkg_data(BIG+2*n+(i>>3),1,tile);
            }
        }
    }
    for(i=0;i<16;i++) tile[i]=0;
    set_bkg_data(0,1,tile);
    for(n=0;n<22;n++) {
        for(i=0;i<8;i++) row(i,pattern[n]+8*i);
        set_bkg_data(HEART+n,1,tile);
        if(n==1) set_sprite_data(44,1,tile);
    }
    make_actor(0,face,0);
    make_actor(8,face,1);
    make_actor(16,body,0);
    make_actor(24,jump,0);
    make_actor(32,salute,0);
    for(i=0;i<8;i++) row(i,key[i]);
    set_sprite_data(40,1,tile);
    for(i=0;i<8;i++) row(i,diamond[i]);
    set_sprite_data(42,1,tile);
    for(i=0;i<16;i++) tile[i]=0;
    set_sprite_data(41,1,tile);
    set_sprite_data(43,1,tile);
    set_sprite_data(45,1,tile);
}
static uint8_t buf[20],pal[20];
static void blank(void) {
    uint8_t i;
    for(i=0;i<20;i++) buf[i]=pal[i]=0;
}
static void flush(uint8_t y) {
    set_bkg_tiles(0,y,20,1,buf);
    VBK_REG=1;
    set_bkg_tiles(0,y,20,1,pal);
    VBK_REG=0;
}
static uint8_t glyph(char c) {
    if(c>='A') return c-'A'+1;
    if(c>='0') return c-'0'+27;
    if(c=='&') return 37;
    if(c=='!') return 38;
    if(c=='/') return 39;
    if(c=='*') return STAR;
    return 0;
}
static void put(uint8_t x,const char *p,uint8_t color) {
    while(*p) {
        pal[x]=color;
        buf[x++]=glyph(*p++);
    }
}
static void center(uint8_t y,const char *p,uint8_t color) {
    uint8_t n=0;
    while(p[n]) n++;
    blank();
    put((20-n)>>1,p,color);
    flush(y);
}
static void banner(uint8_t y,const char *p,uint8_t color) {
    uint8_t i,n=0,j;
    while(p[n]) n++;
    blank();
    put((20-n)>>1,p,color);
    for(i=0;i<20;i++) if(buf[i]) buf[i]=BIG+2*(buf[i]-1);
    for(j=0;j<2;j++) {
        flush(y+j);
        for(i=0;i<20;i++) if(buf[i]) buf[i]++;
    }
}
static void stage(void) {
    uint8_t x,y,j,t,c;
    for(y=2;y<12;y++) {
        for(x=0;x<20;x++) {
            j=x<10?x:19-x;
            c=4;
            t=y<8?SKY:HAZE;
            if((x*7+y*3)%17==0) t=GLEAM;
            if(y==10 || (y==9 && (j==3 || j==8))) t=TOWER;
            if(y==3 && (j==4 || j==9)) t=DROP;
            if(y==2) { t=CORD;c=6; }
            if(j<2 || (j<3 && y<5)) {
                t=j==0?VELVET:EDGE;
                if(y==7) t=TIE;
                if(y<4) t=FOLD;
                c=5;
            }
            if(y==11) { t=(x&1)?LAMP:FLOOR;c=6; }
            buf[x]=t;
            pal[x]=c|(x<10?0:32);
        }
        flush(y);
    }
}
static void sprite(uint8_t i,uint8_t t,uint8_t x,uint8_t y,uint8_t color) {
    set_sprite_prop(i,color);
    set_sprite_tile(i,t);
    move_sprite(i,x+8,y+16);
}
static void cat(uint8_t side,uint8_t x,uint8_t h,uint8_t pose,uint8_t smile) {
    uint8_t i,k=side*8,attr=side?33:0,y=56-h;
    for(i=0;i<4;i++) {
        sprite(k++,2*i+8*smile,x,y,attr);
        sprite(k++,16+2*i+8*pose,x,y+16,attr);
        x+=side?248:8;
    }
    sprite(16+side,40,side?x+20:x-21,y-7,2);
}
static const int8_t skew[]={-1,2,-3,1,-2,2,-2,3,-3};
static const int8_t kick[]={0,0,0,-2,-1,2,3,-2,2};
static const uint16_t scale[]={1547,1650,1714,1798,1849,1881,1923,1949};
static void note(uint8_t n) {
    NR21_REG=0x80;
    NR22_REG=0x83;
    NR23_REG=(uint8_t)scale[n];
    NR24_REG=0x80|(scale[n]>>8);
}
static void noise(uint8_t success) {
    NR42_REG=success?0x62:0x94;
    NR43_REG=success?0x34:0x65;
    NR44_REG=0x80;
}
enum {TITLE, LEAP, BOW, LOST, WON};
static uint8_t state,flight,duration,index,miss,stars,age,hit,bonus,bar,prev;
static int8_t tilt;
static void hide_fx(void) {
    uint8_t i;
    for(i=18;i<40;i++) move_sprite(i,0,0);
}
static void hud(void) {
    uint8_t i;
    blank();
    put(1,"ACT",7);
    buf[5]=28+index/3;
    for(i=0;i<3;i++) {
        buf[8+i]=i+miss<3?HEART:CROSS;
        pal[8+i]=i+miss<3?1:7;
    }
    buf[14]=STAR;
    buf[16]=27+stars/10;
    buf[17]=27+stars%10;
    flush(0);
    blank();
    for(i=0;i<9;i++) {
        buf[2*i+1]=i<index?STAR:i==index?STOP:EMPTY;
        pal[2*i+1]=i==index?3:0;
    }
    flush(1);
}
static void command(void) {
    uint8_t n=tilt<0?-tilt:tilt;
    const char *cmd;
    if(!n) { banner(15,"IN SYNC",3); return; }
    if(tilt<0) cmd=n==1?"A":n==2?"A A":n==3?"A A A":n==4?"A A A A":"A A A A A";
    else cmd=n==1?"B":n==2?"B B":n==3?"B B B":n==4?"B B B B":"B B B B B";
    banner(15,cmd,tilt<0?2:1);
}
static void clockbar(void) {
    uint8_t i;
    blank();
    for(i=0;i<18;i++) {
        buf[1+i]=i<bar?BAR:EMPTY;
        pal[1+i]=bar<5?1:0;
    }
    flush(12);
}
static void leap(void) {
    uint8_t i;
    state=LEAP;
    flight=bonus=0;
    duration=index<3?108:index<6?96:72;
    tilt=skew[index];
    hide_fx();
    hud();
    bar=18;
    clockbar();
    blank();
    flush(13);
    for(i=2;i<19;i++) {
        buf[i]=(i&1)?RAIL:DOT;
        pal[i]=i<10?1:2;
    }
    buf[10]=STOP;
    pal[10]=3;
    put(0,"B",1);
    put(19,"A",2);
    flush(14);
    command();
    if(!kick[index]) center(17,"CENTER TO LAND",7);
    else center(17,kick[index]==1?"THEN B":kick[index]==2?"THEN B B":kick[index]==3?"THEN B B B":kick[index]==-1?"THEN A":kick[index]==-2?"THEN A A":"THEN A A A",0);
    note(index%3);
}
static void result(void) {
    hide_fx();
    state=miss==3?LOST:WON;
    banner(12,miss==3?"CURTAIN FALLS":"STANDING OVATION",miss==3?1:0);
    blank();
    flush(14);
    put(3,"STARS",0);
    buf[10]=27+stars/10;
    buf[11]=27+stars%10;
    put(12,"/15",7);
    flush(15);
    blank();
    flush(16);
    center(17,"START TO RETRY",3);
}
static void land(void) {
    state=BOW;
    age=0;
    hit=!tilt;
    if(hit) stars++;
    else miss++;
    noise(hit);
    note(hit?4:0);
    hide_fx();
    hud();
    blank();
    flush(12);
    flush(13);
    flush(14);
    banner(15,hit?(bonus?"DOUBLE BRAVO!":"BRAVO!"):"STUMBLE!",hit?0:1);
    center(17,hit?"*   *   *":"LOST A HEART",hit?3:7);
}
static void play(uint8_t press) {
    int8_t before=tilt;
    uint8_t newbar,h,l,r,d;
    if((press&(J_A|J_B))==J_A && tilt<4) tilt++;
    if((press&(J_A|J_B))==J_B && tilt>-4) tilt--;
    if(before!=tilt) {
        note(!tilt?6:(press&J_A)?3:2);
        command();
    }
    flight++;
    if(flight==duration) { land();return; }
    if(flight+flight==duration && kick[index]) {
        if(!tilt) { bonus=1;stars++;hud(); }
        tilt+=kick[index];
        if(tilt>4) tilt=4;
        if(tilt<-4) tilt=-4;
        command();
        note(bonus?7:1);
        center(17,bonus?"* APEX BONUS *":"CENTER TO LAND",bonus?0:7);
    }
    newbar=18-((uint16_t)flight*18/duration);
    if(newbar!=bar) {bar=newbar;clockbar();}
    d=(uint16_t)flight*64/duration;
    h=(uint16_t)d*(64-d)>>5;
    l=h-tilt*2;
    r=h+tilt*2;
    if(l>128) l=0;
    if(r>128) r=0;
    if(l>34) l=34;
    if(r>34) r=34;
    cat(0,26+(h>>2),l,1,!tilt);
    cat(1,126-(h>>2),r,1,!tilt);
    sprite(18,42,80+tilt*16,112,!tilt?3:2);
    sprite(19,42,bar*8,96,2);
}
static void pose(void) {
    uint8_t i,h=(age>>4)&1;
    cat(0,26,h,hit?2:0,hit);
    cat(1,126,h,hit?2:1,hit);
    if(hit) for(i=0;i<14;i++) {
        sprite(20+i,44,12+10*i,22+((age*2+i*13)&63),i%3+2);
    }
}
void main(void) {
    uint8_t keys,press;
    DISPLAY_OFF;
    cpu_fast();
    set_bkg_palette(0,8,bg);
    set_sprite_palette(0,5,fg);
    make_art();
    stage();
    banner(0,"BRASS & BOW",0);
    center(12,"LAND TOGETHER",0);
    center(13,"CENTER THE DIAMOND",7);
    center(14,"B LENDS LEFT",1);
    center(15,"A LENDS RIGHT",2);
    center(16,"TAP ONCE PER LETTER",7);
    center(17,"START TO DANCE",3);
    SPRITES_8x16;
    SHOW_BKG;
    SHOW_SPRITES;
    DISPLAY_ON;
    NR52_REG=0x80;
    NR50_REG=0x77;
    NR51_REG=0xFF;
    while(1) {
        vsync();
        keys=joypad();
        press=keys&~prev;
        prev=keys;
        if(state==LEAP) play(press);
        else if(state==BOW) {
            pose();
            age++;
            if(age==6 && hit) {noise(1);note(6);}
            if(age==12 && hit) {noise(1);note(7);}
            if(age==27) {
                if(miss==3 || ++index==9) result();
                else leap();
            }
        } else {
            if(state==TITLE) {
                cat(0,26,(age>>4)&1,0,(age>>5)&1);
                cat(1,126,1-((age>>4)&1),2,1-((age>>5)&1));
            } else pose();
            age++;
            if(press&(J_START|J_A)) {
                index=miss=stars=0;
                leap();
            }
        }
    }
}
