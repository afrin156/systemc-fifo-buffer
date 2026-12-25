#include <cstdlib>
#include <iostream>
#include <queue>
#include "fifo.h"

static const int DEPTH = 8;

SC_MODULE(Testbench) {
    sc_in<bool> clk, full, empty;
    sc_in<sc_uint<8> > dout;
    sc_out<bool> rst_n, wr_en, rd_en;
    sc_out<sc_uint<8> > din;

    std::queue<unsigned> model;   // reference model
    unsigned last_out = 0;
    int checks = 0, errors = 0;

    void check(bool ok, const char* what) {
        ++checks;
        if (!ok) { ++errors; std::cout << "FAIL " << what << " at " << sc_time_stamp() << std::endl; }
    }

    // Drive inputs on the falling edge, check results after the rising edge
    void cycle(bool wr, bool rd, unsigned data) {
        wait(clk.negedge_event());
        wr_en.write(wr); rd_en.write(rd); din.write(data);
        const bool can_wr = wr && model.size() < DEPTH;
        const bool can_rd = rd && !model.empty();
        wait(clk.posedge_event());
        wait(1, SC_NS);
        if (can_rd) { last_out = model.front(); model.pop(); }
        if (can_wr) model.push(data);
        check(dout.read() == last_out, "dout");
        check(full.read() == (model.size() == DEPTH), "full flag");
        check(empty.read() == model.empty(), "empty flag");
    }

    void run() {
        rst_n.write(false);
        wait(clk.negedge_event());
        wait(clk.negedge_event());
        rst_n.write(true);

        std::cout << "Test 1: fill the FIFO, then overflow" << std::endl;
        for (int i = 0; i < DEPTH + 2; ++i) cycle(true, false, 10 + i);

        std::cout << "Test 2: drain the FIFO, then underflow" << std::endl;
        for (int i = 0; i < DEPTH + 2; ++i) cycle(false, true, 0);

        std::cout << "Test 3: simultaneous read and write" << std::endl;
        cycle(true, false, 100);
        for (int i = 0; i < 20; ++i) cycle(true, true, 101 + i);

        std::cout << "Test 4: random traffic" << std::endl;
        std::srand(1);
        for (int i = 0; i < 500; ++i)
            cycle(std::rand() % 2, std::rand() % 2, std::rand() % 256);

        std::cout << "Checks: " << checks << ", Errors: " << errors << std::endl;
        std::cout << (errors ? "TEST FAILED" : "TEST PASSED") << std::endl;
        sc_stop();
    }

    SC_CTOR(Testbench) { SC_THREAD(run); }
};

int sc_main(int, char*[]) {
    sc_clock clk("clk", 10, SC_NS);
    sc_signal<bool> rst_n, wr_en, rd_en, full, empty;
    sc_signal<sc_uint<8> > din, dout;

    Fifo<DEPTH> fifo("fifo");
    fifo.clk(clk); fifo.rst_n(rst_n); fifo.wr_en(wr_en); fifo.rd_en(rd_en);
    fifo.din(din); fifo.dout(dout); fifo.full(full); fifo.empty(empty);

    Testbench tb("tb");
    tb.clk(clk); tb.rst_n(rst_n); tb.wr_en(wr_en); tb.rd_en(rd_en);
    tb.din(din); tb.dout(dout); tb.full(full); tb.empty(empty);

    sc_trace_file* tf = sc_create_vcd_trace_file("fifo_waves");
    sc_trace(tf, clk, "clk");     sc_trace(tf, rst_n, "rst_n");
    sc_trace(tf, wr_en, "wr_en"); sc_trace(tf, rd_en, "rd_en");
    sc_trace(tf, din, "din");     sc_trace(tf, dout, "dout");
    sc_trace(tf, full, "full");   sc_trace(tf, empty, "empty");

    sc_start();
    sc_close_vcd_trace_file(tf);
    return tb.errors ? 1 : 0;
}
