; VOICE LINK -- two host commands of our own on payload B (the core of tracks 1-4), so the
; ColdFire can put a block into this core's Y memory, and read one back.
;
; Stock's two host-command handlers (vector P:$10, a block in; P:$12, a block out) program a
; DMA channel from two host words, an address and a count, and reach X only, through a
; mask that keeps the address inside the frame's bank. These are the same two handlers with
; Y as the memory space and the address taken whole (16 bits):
;   vl_in    host command $12 (the vector at P:$24): the block goes to the half of y:$800 / y:$a00
;            that the next frame reads (below); a2 and a0 are kept in y:$9b8, y:$9b9
;   vl_out   host command $13 (the vector at P:$26): the block comes from y:(address)
; The ColdFire sends them as it sends stock's, from a step of its own in the transfer chain
; (modules/multi/multi.s, VOICE LINK TEST). a1 is kept in the cells stock's handlers use
; (x:$200, x:$201): host commands share one interrupt level, so they never nest.
;
; Every form here has a stock site: the handlers are P:$36d..$38a of payload B, with one bit
; of each DMA control word changed (DCR0 destination space, DCR1 source space: X to Y).
vl_in:
        move    a1,x:>$200
        move    a2,y:>$9b8
        move    a0,y:>$9b9
        movep   x:<<$ffffc6,a1          ; M_HORX: the host's address word, taken and not used
        move    x:>$207,a               ; the bank this frame consumes ($4000 or $2000, set at the frame's head
        and     #>$4000,a               ; with stock's host masks): the block is for the next frame, so it
        asr     #$5,a,a                 ; goes to the half that frame reads (vl_mix): y:$a00 while $4000 is
        add     #>$800,a                ; consumed, y:$800 while $2000 is
        movep   a1,x:<<$ffffee          ; M_DDR0
        movep   x:<<$ffffc6,a1          ; the count
        and     #>$ffff,a
        movep   a1,x:<<$ffffed          ; M_DCO0
        movep   #>$8e82c4,x:<<$ffffec   ; M_DCR0: stock's word with the destination space Y
        move    y:>$9b9,a0
        move    y:>$9b8,a2
        move    x:>$200,a1
        rti
vl_out:
        move    a1,x:>$201
        movep   x:<<$ffffc6,a1
        and     #>$ffff,a
        movep   a1,x:<<$ffffeb          ; M_DSR1
        movep   x:<<$ffffc6,a1
        and     #>$ffff,a
        movep   a1,x:<<$ffffe9          ; M_DCO1
        movep   #>$8e8a51,x:<<$ffffe8   ; M_DCR1: stock's word with the source space Y
        move    x:>$201,a1
        rti
; ---------------------------------------------------------------------------
; vl_mix -- MULTI's voices on the DSP: added to the track's block before the amp stage, and
; (stage 3) filtered here, a filter and a gain a voice.
;
; Reached from the per-track path at P:$221: the voice engine has written the track's 16
; frames to x:0 (P:$1a4..$21e) and the amp stage (func_38b / func_390: the envelope, VOL,
; BAL) has not run yet, so the voices get the track's amp as they do when the ColdFire mixes
; them into the track's stream. `move x:>$20a,r7` becomes `jsr >vl_mix` and is replayed
; last. a, b, x0, x1, y0, y1, r0-r7, n2-n4, n7 are free at the site (the code after it loads
; every register it reads), and every m register is linear (m6 is put back at P:$21f).
; At P:$29c, after the amp stage, the voices came out 3.66 times too loud on a track at its
; default VOL.
;
; The ColdFire sends a block a frame (modules/multi/multi.s, .vl_send) by vl_in, which puts it in
; one of two halves, y:$800 and y:$a00, as stock's own blocks go to one of two banks: a block
; that arrives during a frame is for the next one. The half is the DSP's choice alone, from the
; bank word it set at the frame's head (x:$207), so it does not matter when in the frame the
; block arrives. (With the ColdFire choosing the half from its ping word, the port played every
; other block twice.)
; Every host word is 16 bits under a stale byte.
;
; Word 0 of a half says what it holds, for which track (x:$420's count, 0-3):
;   $5a01 + track   mixed voices (stage 2): +1..+7 a gain a voice ($7fff = full, 0 = none),
;                   +$20 + $20 (v - 1) voice v's 16 frames, left and right, after its gain
;   $5b01 + track   filtered voices (stage 3): +1 the slots written this frame (bit k slot k), then
;                   eight slots of 40 words at +8 + 40 k, slot 0 the primary (the track's own stream
;                   then carries no voice):
;                     +0       flags: 1 sounding, 2 highpass, 4 lowpass, 8 highpass 24 dB, $10 lowpass
;                              24 dB, $20 start the highpass from rest, $40 start the lowpass at the
;                              signal, $80 take slot 0's filter memory first, $100 clear the memory,
;                              $200 the coefficients at +20 are new (else the last ones stand)
;                     +1, +2   the gain at the frame's start and end (Q16, the -12 dB in it)
;                     +4..+19  16 frames, one channel, before the filter and the gain
;                     +20      four stages of five coefficients (Q16): a1 a2 a3 b1 b2 of the
;                              highpass's first and second stage, then the lowpass's
;   anything else   nothing for this track
; The filter is mflt.c's (the TPT state-variable stage, the same coefficients):
;   v3 = x - ic2, v1 = a1 ic1 + a2 v3, v2 = ic2 + a2 ic1 + a3 v3, ic1 = 2 v1 - ic1, ic2 = 2 v2 - ic2;
;   lowpass v2, highpass x - 2 (b1 ic1 + b2 v3) - v2.
; A voice's frames are worked on at an eighth of their level (resonance has three bits of room)
; in y:$9a0..$9af; its memory is eight words at y:$960 + 8 k (ic1, ic2 a stage); its coefficients
; as fractions are 20 words at y:$b60 + 20 k; y:$9ba the slot's flags, y:$9bb the slots still to do.
vl_mix:
        move    #>$a00,r3
        move    x:>$207,a               ; the bank this frame consumes
        and     #>$4000,a
        beq     vl_half
        move    #>$800,r3
vl_half:
        move    y:(r3),a
        and     #>$ffff,a
        move    a1,x0
        move    x:>$420,b
        add     #>$5a01,b
        cmp     x0,b
        beq     vl_st
        add     #>$100,b
        cmp     x0,b
        beq     vl_flt
        bra     vl_done

; ---- mixed voices
vl_st:
        move    r3,r4
        move    #>$20,n4
        move    (r3)+
        move    (r4)+n4                 ; voice 1's frames
        do      #<$7,vl_vend
        move    y:(r3)+,a               ; this voice's gain
        asl     #$8,a,a
        move    a1,y0
        move    #$0,r5
        do      #<$20,vl_send
        move    y:(r4)+,a
        asl     #$8,a,a
        move    a1,x0
        move    x:(r5),a
        mac     y0,x0,a
        move    a,x:(r5)+
vl_send:
        nop
vl_vend:
        bra     vl_done

; ---- filtered voices: slot 7 down to slot 0, so a slot that takes slot 0's memory has it
; before slot 0 clears its own
vl_flt:
        move    (r3)+
        move    y:(r3)-,a               ; the slots written this frame, bit k slot k: a slot past the
        and     #>$ff,a                 ; highest written is not sent, and holds an earlier frame's words
        move    a1,y:>$9bb
        move    #>$120,n3
        move    #>$998,r2               ; slot 7's memory
        move    #>$bec,r7               ; and its coefficients
        move    (r3)+n3                 ; slot 7
        do      #<$8,vl_sle
        move    y:>$9bb,a
        asl     a
        move    a1,y:>$9bb
        and     #>$100,a
        beq     vl_next
        move    y:(r3),a
        and     #>$ffff,a
        move    a1,y:>$9ba
        and     #>$1,a
        beq     vl_next
        move    y:>$9ba,a
        and     #>$80,a
        beq     vl_ncp
        move    #>$960,r0
        move    r2,r1
        do      #<$8,vl_cpe
        move    y:(r0)+,x0
        move    x0,y:(r1)+
vl_cpe:
        nop
vl_ncp:
        move    y:>$9ba,a
        and     #>$100,a
        beq     vl_nzr
        clr     a
        move    r2,r1
        do      #<$8,vl_zre
        move    a,y:(r1)+
        nop
vl_zre:
        nop
vl_nzr:
        lua     (r3+4),r0               ; the frames: 16 bits to 24, an eighth of the level
        move    #>$9a0,r5
        do      #<$10,vl_xin
        move    y:(r0)+,a
        asl     #$8,a,a
        move    a1,x0
        move    x0,a
        asr     #$3,a,a
        move    a,y:(r5)+
vl_xin:
        nop
        move    y:>$9ba,a               ; a highpass brought in starts from rest
        and     #>$20,a
        beq     vl_nsh
        clr     a
        move    r2,r1
        do      #<$4,vl_she
        move    a,y:(r1)+
        nop
vl_she:
        nop
vl_nsh:
        move    y:>$9ba,a               ; a lowpass brought in starts at the signal (0 behind a highpass)
        and     #>$40,a
        beq     vl_nsl
        clr     b
        move    y:>$9ba,a
        and     #>$2,a
        bne     vl_slz
        move    y:>$9a0,b
vl_slz:
        clr     a
        lua     (r2+4),r1
        move    a,y:(r1)+
        move    b,y:(r1)+
        move    a,y:(r1)+
        move    b,y:(r1)+
vl_nsl:
        move    y:>$9ba,a               ; new coefficients: the slot's 20 words to fractions, kept
        and     #>$200,a
        beq     vl_ncf
        lua     (r3+20),r0
        move    r7,r4
        do      #<$14,vl_xcf
        move    y:(r0)+,a
        and     #>$ffff,a
        asl     #$7,a,a
        move    a1,y:(r4)+
vl_xcf:
        nop
vl_ncf:
        move    y:>$9ba,a               ; the highpass: one stage, or two
        and     #>$2,a
        beq     vl_nhp
        move    r7,r6
        move    r2,r1
        bsr     vl_hp
        move    y:>$9ba,a
        and     #>$8,a
        beq     vl_nhp
        lua     (r7+5),r6
        lua     (r2+2),r1
        bsr     vl_hp
vl_nhp:
        move    y:>$9ba,a               ; the lowpass
        and     #>$4,a
        beq     vl_nlp
        lua     (r7+10),r6
        lua     (r2+4),r1
        bsr     vl_lp
        move    y:>$9ba,a
        and     #>$10,a
        beq     vl_nlp
        lua     (r7+15),r6
        lua     (r2+6),r1
        bsr     vl_lp
vl_nlp:
        lua     (r3+1),r0               ; the gain: from the frame's start to its end, a step a frame
        move    #>$9a0,r5
        move    y:(r0)+,a
        and     #>$ffff,a
        asl     #$7,a,a
        move    a1,x0
        move    y:(r0)+,a
        and     #>$ffff,a
        asl     #$7,a,a
        move    a1,y0
        move    y0,b
        sub     x0,b
        asr     #$4,b,b
        move    b,y1                    ; the step
        move    x0,b                    ; the gain
        move    #$0,r0
        do      #<$10,vl_gne
        move    b,y0
        move    y:(r5)+,x0
        mpy     y0,x0,a
        asl     #$3,a,a                 ; the level back
        move    a,x0
        move    x:(r0),a
        add     x0,a
        move    a,x:(r0)+
        move    x:(r0),a
        add     x0,a
        move    a,x:(r0)+
        add     y1,b
vl_gne:
        nop
vl_next:
        move    #>$28,n3
        move    #$8,n2
        move    #>$14,n7
        move    (r3)-n3
        move    (r2)-n2
        move    (r7)-n7
        nop
vl_sle:
vl_done:
        move    x:>$20a,r7              ; the displaced instruction
        rts

; a lowpass stage over the 16 frames at y:$9a0, its memory at y:(r1), its coefficients at y:(r6)
vl_lp:
        move    y:(r1)+,x1              ; ic1
        move    y:(r1)-,y1              ; ic2
        move    #>$9a0,r5
        do      #<$10,vl_xlp
        move    r6,r4
        move    y:(r5),a
        sub     y1,a
        move    a,x0                    ; v3
        move    y:(r4)+,y0
        mpy     x1,y0,a
        move    y:(r4)+,y0
        mac     y0,x0,a                 ; v1
        mpy     x1,y0,b
        move    y:(r4)+,y0
        mac     y0,x0,b
        add     y1,b                    ; v2
        asl     a
        sub     x1,a
        move    a,x1
        move    b,y:(r5)+
        asl     b
        sub     y1,b
        move    b,y1
vl_xlp:
        nop
        move    x1,y:(r1)+
        move    y1,y:(r1)+
        rts

; a highpass stage
vl_hp:
        move    y:(r1)+,x1
        move    y:(r1)-,y1
        move    #>$9a0,r5
        do      #<$10,vl_xhp
        move    r6,r4
        lua     (r6+3),r0
        move    y:(r5),a
        sub     y1,a
        move    a,x0                    ; v3
        move    y:(r0)+,y0
        mpy     x1,y0,b
        move    y:(r0)+,y0
        mac     y0,x0,b                 ; k/2 v1
        asl     b
        move    y:(r5),a
        sub     b,a
        move    a,y:(r5)                ; x - k v1
        move    y:(r4)+,y0
        mpy     x1,y0,a
        move    y:(r4)+,y0
        mac     y0,x0,a                 ; v1
        mpy     x1,y0,b
        move    y:(r4)+,y0
        mac     y0,x0,b
        add     y1,b                    ; v2
        asl     a
        sub     x1,a
        move    a,x1
        move    y:(r5),a
        sub     b,a
        move    a,y:(r5)+               ; x - k v1 - v2
        asl     b
        sub     y1,b
        move    b,y1
vl_xhp:
        nop
        move    x1,y:(r1)+
        move    y1,y:(r1)+
        rts
