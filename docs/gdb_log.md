# GDB practice log (not yet performed)
Build with debug symbols. Run `gdb ./build/otari_roster` on the Oracle VM.

Session 1: `set print object on`, `break run_round`, `run`, choose 2, `print *roster[0]`. Record actual output and explain derived type.

Session 2: `break Combatant::take_damage`, `run`, choose 2 until breakpoint, `watch current_hp`, `continue`. Record actual output and explain the change. If a bug is found, record the actual fix and commit.
