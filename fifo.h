#ifndef FIFO_H
#define FIFO_H
#include <systemc.h>

// Synchronous FIFO: circular buffer with read/write pointers and a counter.
template <int DEPTH = 8>
SC_MODULE(Fifo) {
    static_assert(DEPTH > 0, "DEPTH must be positive");

    sc_in<bool> clk, rst_n, wr_en, rd_en;
    sc_in<sc_uint<8> > din;
    sc_out<sc_uint<8> > dout;
    sc_out<bool> full, empty;

    void process() {
        if (!rst_n.read()) {                 // synchronous, active-low reset
            wr_ptr = rd_ptr = count = 0;
            dout.write(0);
        } else {
            // Decide from the state BEFORE this clock edge
            const bool do_write = wr_en.read() && count < DEPTH;
            const bool do_read  = rd_en.read() && count > 0;

            if (do_read) {
                dout.write(mem[rd_ptr]);
                rd_ptr = (rd_ptr + 1) % DEPTH;
            }
            if (do_write) {
                mem[wr_ptr] = din.read();
                wr_ptr = (wr_ptr + 1) % DEPTH;
            }
            count += int(do_write) - int(do_read);
        }
        full.write(count == DEPTH);
        empty.write(count == 0);
    }

    SC_CTOR(Fifo) : wr_ptr(0), rd_ptr(0), count(0) {
        SC_METHOD(process);
        sensitive << clk.pos();
        dont_initialize();
    }

private:
    sc_uint<8> mem[DEPTH];
    int wr_ptr, rd_ptr, count;
};
#endif
