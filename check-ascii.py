"""Run only original synthetic PE fixtures against an ordinary host runner."""
import subprocess, sys
runner=sys.argv[1] if len(sys.argv)>1 else './w32'
for path,code,expected in (
    ('asciitest.exe',73,'ExitProcess(73)'),
    ('ascii-high.exe',127,'invalid bounded ASCII navigation string'),
    ('ascii-prev.exe',127,'CharPrevA outside bounded string'),
    ('ascii-copy.exe',127,'invalid lstrcpynA destination or overlap'),
    ('ascii-overlap.exe',127,'invalid lstrcatA destination or overlap'),
    ('ascii-large.exe',127,'invalid bounded ASCII navigation string'),
    ('title.exe',75,'ExitProcess(75)'),
    ('titleout.exe',127,'invalid GetFileTitleA destination or overlap'),
    ('titleovr.exe',127,'invalid GetFileTitleA destination or overlap'),
    ('titlelong.exe',127,'invalid bounded GetFileTitleA path'),
    ('datefmt.exe',76,'ExitProcess(76)'),
    ('datefin.exe',127,'invalid date/time SYSTEMTIME span'),
    ('datefout.exe',127,'invalid date/time destination or overlap'),
    ('locale.exe',77,'ExitProcess(77)'),
    ('locout.exe',127,'invalid locale information destination'),
    ('locro.exe',127,'invalid locale information destination'),
):
    r=subprocess.run([runner,path],capture_output=True,text=True,timeout=5)
    assert r.returncode==code and expected in r.stdout+r.stderr,(path,r)
print('16 bounded ASCII utility checks passed')
