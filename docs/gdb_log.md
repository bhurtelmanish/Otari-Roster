cd ~/Otari-Roster

if [ -s /tmp/session1.txt ] && [ -s /tmp/session2.txt ]; then
{
echo "# Maintenance - GDB Debugging Log"
echo ""
echo "Author: Manish Bhurtel"
echo "Project: Otari Encounter Roster"
echo ""
echo "## Session 1: Polymorphism"
echo ""
echo "I used GDB to inspect derived objects through Combatant pointers."
echo '```text'
cat /tmp/session1.txt
echo '```'
echo ""
echo "Conclusion: GDB identified Hero and Monster objects through base class pointers."
echo ""
echo "## Session 2: Damage and HP"
echo ""
echo "I used a breakpoint and hardware watchpoint to observe changes in current_hp."
echo '```text'
cat /tmp/session2.txt
echo '```'
echo ""
echo "Conclusion: The watchpoint showed HP changing from 4 to -4 after receiving 8 damage. The next statement clamps negative HP to zero."
echo ""
echo "## Bug Fixed"
echo ""
echo "The compiler reported two definitions of main(). I removed the duplicate function from app/main.cpp."
} > docs/gdb_log.md
else
echo "Missing GDB logs. Check /tmp/session*.txt"
fi
