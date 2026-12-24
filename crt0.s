.segment "HEADER"
    .byte "NES", $1A, $02, $01, $01, $00, 0,0,0,0,0,0,0,0

.segment "ZEROPAGE"
ptr1: .res 2
sreg: .res 2
c_sp: .res 2
_nmi_count: .res 1
.exportzp ptr1, sreg, c_sp, _nmi_count

.segment "STARTUP"
.export _read_pad, pusha, booleq, boolugt, __STARTUP__
.export decsp1, decsp2, decsp5, incsp1, incsp2, incsp3, incsp4, incsp5, incsp8
.import _main

__STARTUP__:
reset:
    sei
    cld
    ldx #$40
    stx $4017
    ldx #$FF
    txs
    inx
    stx $2000
    stx $2001
    stx $4010
:   bit $2002
    bpl :-
    txa
clear_ram:
    sta $0000, x
    sta $0100, x
    sta $0200, x
    sta $0300, x
    sta $0400, x
    sta $0500, x
    sta $0600, x
    sta $0700, x
    inx
    bne clear_ram
:   bit $2002
    bpl :-
    lda #<($0800)
    sta c_sp
    lda #>($0800)
    sta c_sp+1
    jmp _main

booleq:
    bne @f
    lda #$01
    ldx #$00
    rts
@f: lda #$00
    tax
    rts

boolugt:
    beq @f
    bcs @t
@f: lda #$00
    tax
    rts
@t: lda #$01
    ldx #$00
    rts

pusha:
    ldy c_sp
    beq @dh
    dec c_sp
    ldy #$00
    sta (c_sp), y
    rts
@dh: dec c_sp+1
    dec c_sp
    sta (c_sp), y
    rts

decsp1: lda c_sp
    bne @ok
    dec c_sp+1
@ok: dec c_sp
    rts
decsp2: lda c_sp
    sec
    sbc #$02
    sta c_sp
    bcs @d2
    dec c_sp+1
@d2: rts
decsp5: lda c_sp
    sec
    sbc #$05
    sta c_sp
    bcs @d5
    dec c_sp+1
@d5: rts
incsp1: inc c_sp
    bne @i1
    inc c_sp+1
@i1: rts
incsp2: lda #$02
    clc
    adc c_sp
    sta c_sp
    bcc @i2
    inc c_sp+1
@i2: rts
incsp3: lda #$03
    clc
    adc c_sp
    sta c_sp
    bcc @i3
    inc c_sp+1
@i3: rts
incsp4: lda #$04
    clc
    adc c_sp
    sta c_sp
    bcc @i4
    inc c_sp+1
@i4: rts
incsp5: lda #$05
    clc
    adc c_sp
    sta c_sp
    bcc @i5
    inc c_sp+1
@i5: rts
incsp8: lda #$08
    clc
    adc c_sp
    sta c_sp
    bcc @i8
    inc c_sp+1
@i8: rts

nmi:
    pha
    lda #$00
    sta $2003
    lda #$02
    sta $4014
    inc _nmi_count
    pla
    rti

irq:
    rti

_read_pad:
    lda #$01
    sta $4016
    lda #$00
    sta $4016
    ldx #$08
@loop:
    lda $4016
    lsr a
    rol $10
    dex
    bne @loop
    lda $10
    ldx #$00
    rts

.segment "VECTORS"
    .word nmi, reset, irq

.segment "CHARS"
    .incbin "tiles.chr"
