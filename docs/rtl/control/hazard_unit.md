# Hazard unit

The hazard unit is a general combinational system that compares the registers being transported in different parts of the processor, and drives MUXes in earlier stages if future stages have been altered. This allows for us to handle data hazards without inserting NOPs.

The only exception to this is load-use hazards. As in other systems, this forces a 1-cycle compulsory "stall" for consecutive stores and reads. While unfortunate, this is an inevitable consequence of a clocked memory.
