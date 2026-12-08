"""Run the assembled REF path against the 7427 functional simulator."""

from pathlib import Path
import sys

HERE = Path(__file__).resolve().parent
SIM_ROOT = HERE.parents[1] / "hac31_romsim"
sys.path.insert(0, str(SIM_ROOT))

from romsim.simulator import Simulator


def main():
    sim = Simulator.from_profile_file(
        SIM_ROOT / "romsim/profiles/gm_16197427_31.json"
    )
    sim.load_bin(HERE / "build/7427-bringup.bin", base=0x7100)
    sim.reset()
    sim.inputs.adc[4:7] = [71, 93, 115]
    memory = sim.memory

    def edge(period, expected_rpm, expected_valid):
        previous_pc = sim.cpu.s.pc
        previous_sp = sim.cpu.s.sp
        previous_events = memory.read16(0x08)
        memory.asic.write8(0x3FC0, period >> 8)
        memory.asic.write8(0x3FC1, period & 0xFF)
        sim.request_interrupt("irq")
        for _ in range(80):
            sim.step_instruction()
            if sim.cpu.s.pc == previous_pc and not sim.pending_interrupts:
                break
        else:
            raise AssertionError("REF IRQ did not return to interrupted code")
        assert sim.cpu.s.sp == previous_sp
        assert memory.read16(0x08) == (previous_events + 1) & 0xFFFF
        assert memory.read16(0x0A) == period
        assert memory.read16(0x0C) == expected_rpm
        assert memory.read8(0x0F) == expected_valid

    sim.run(max_instructions=200)
    assert memory.read8(0x0E) == 128
    edge(1229, 0, 0)               # First edge only primes the interval.
    edge(1229, 799, 1)
    edge(307, 3202, 1)
    edge(16, 61440, 1)             # Exact FDIV boundary.
    edge(15, 0, 0)
    edge(0, 0, 0)
    edge(0xFFFF, 0, 0)
    edge(4915, 200, 1)

    # Seed the count near rollover without running 65,536 interrupts.
    memory.write16(0x08, 0xFFFF)
    edge(1228, 800, 1)
    assert memory.read16(0x08) == 0

    edge(1228, 800, 1)
    for _ in range(35000):
        sim.step_instruction()
        if memory.read8(0x0E) == 128 and memory.read8(0x0F) == 0 and memory.read16(0x0C) == 0:
            break
    else:
        raise AssertionError(f"REF did not expire: age={memory.read8(0x0E)}, pc={sim.cpu.s.pc:04x}")
    assert memory.read8(0x0F) == 0
    assert memory.read16(0x0C) == 0
    assert memory.read16(0x0A) == 1228
    sim.run(max_instructions=200)
    assert [memory.read8(i) for i in range(4, 8)] == [1, 71, 93, 115]
    edge(1229, 0, 0)
    edge(1229, 799, 1)
    assert not any(
        event.rw == "W" and 0x3060 <= event.address <= 0x3FFF
        for event in memory.bus_trace
    )
    print("REF capture, RPM, invalid periods, expiry and reacquisition passed")


if __name__ == "__main__":
    main()
