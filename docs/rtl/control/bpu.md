# BPU (Branch Processing Unit)

To speed up the processor, we have elected to build a branch predictor, which should allow a high proportion of branches to require no cycles to resolve. If a prediction is accurate, then branches should require no stalls.

To build the branch predictor, we first did some research into possible techniques, as branch prediction is to this day an active field in processor design. We started with the slides for IAC (i.e. a static predictor, a two-bit FSM predictor), then looked at idiomatic RISC-V designs (i.e. take all negative branches, don't take all positive branches), and some branches discussed in Advanced Computer Architecture and "Computer Architecture: A Quantitative Approach".

We carefully considered the trade-off between complexity and performance of each method, and decided to discount `gshare`-based branch predictors as too complex to implement within the limited timeframe of this project. We would love to implement a full TAGE-based branch predictor, but we eventually settled on the most complex branch predictor we felt we would have time to implement: a hash-indexed set of FSMs for a range of instructions, as discussed in Lecture 11 of IAC.

The design of the branch predictor itself doesn't differ significantly from other implementations of a BHT/BTB system, so the implementation is relatively easy to follow. In short, we maintain a hash table for N instructions, which each contain the PC of the instruction in question (so that hashes can be verified to match the input instruction PC), an FSM for conditional branches (so that branches can be more accurately predicted in the case of loops etc.), and a branch type (in the event of a `JAL`, say, we will always take regardless of the FSM's state).

The only notable adjustment we have made is to accommodate self-modifying code, which will be a distinct possibility once a von Neumann memory model is introduced. As a result, the BHT may contain entries attached to instructions with a branch type of `BRANCH_NONE` (e.g. `ADDI` instructions) that have mistakenly previously been predicted to lead to a jump. The branch type lets us do without a specific `valid` bit for each entry, as self-modifying code can automatically overwrite existing entries in a way that will minimise future prediction misses.

We use a direct hash table for the branch predictor instead of some associative system. This means that we do not need a complex eviction and replacement system - it would be possible to dramatically reduce the accuracy of the branch predictor by repeatedly making jumps of some multiple N instructions.

To iterate the FSM for each BHT entry, we must pass the FSM we have generated at each stage through the pipeline registers to the jumpbox, and then back to the BPU. Otherwise, we would have to make two reads from the BHT in each cycle, and we wanted to write a BPU that could actually be synthesisable.
