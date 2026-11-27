global ComIn
global ComOut

section .text

;http://cdrdv2-public.intel.com/835757/325383-sdm-vol-2abcd.pdf

ComIn:
    mov dx, di
    in  al, dx
    ret

ComOut:
    mov dx, di
    mov al, sil
    out dx, al
    ret