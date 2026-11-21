* task3

.SUBCKT rc_net in out
R1 in out 1k
C1 out 0 100p
.ENDS 

V0 1 0 PULSE(0 5 2u 50n 50n 5u 10u)
X1 1 2 rc_net
X2 2 3 rc_net
X3 3 4 rc_net

.TRAN 0.1u 20u
.PROBE TRAN V(1) V(2) V(3) V(4)
.END