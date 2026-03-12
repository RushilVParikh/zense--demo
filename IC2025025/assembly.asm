.data
n:      .word 7
result: .word 0

.text
.globl main
main:
    la   $t0, n
    lw   $t0, 0($t0)
    la   $t5, result
    li   $t1, 0 
    li   $t2, 1 
    beq  $t0, $zero, store_zero
    li   $t3, 1
    beq  $t0, $t3, store_one
    li   $t3, 2
loop:
    bgt  $t3, $t0, done
    add  $t4, $t1, $t2
    move $t1, $t2
    move $t2, $t4
    addi $t3, $t3, 1
    j    loop
done:
    sw   $t2, 0($t5)
    j    end
store_zero:
    sw   $t1, 0($t5)
    j    end
store_one:
    sw   $t2, 0($t5)
end: