#!/usr/bin/env python3
"""Conservative C-function-body measurement for a matching Japanese build.

Run after a clean stock build and the ordinary objdiff report:
  python3 -m mapfile_parser objdiff_report build/strict-report.json --version jp
  python3 tools/measure_c_function_bodies.py build/strict-report.json

This supplementary measurement does not change standard matched-code progress.
It counts individually sized, non-fallback code symbols in linked C objects,
and excludes archive assembly sources and other unattributed bytes. It is not
a raw compiler-output audit and does not prove original source spelling.
"""
from pathlib import Path
import argparse
import re, subprocess, json
from collections import defaultdict
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("report", type=Path, help="Ordinary objdiff report for the same build")
args = parser.parse_args()
for built, original in (
    ("build/animalforest-jp.z64", "baseroms/jp/baserom-decompressed.z64"),
    ("build/animalforest-jp-compressed.z64", "baseroms/jp/baserom.z64"),
):
    if Path(built).read_bytes() != Path(original).read_bytes():
        raise SystemExit(f"Stock ROM comparison failed: {built}")

pattern = re.compile(r'^\s+\.text\s+0x([0-9a-f]+)\s+0x([0-9a-f]+)\s+(\S+)')
rows = []
for line in Path('build/animalforest-jp.map').read_text().splitlines():
    match = pattern.match(line)
    if match:
        addr, size, path = match.groups()
        if int(addr,16) and int(size,16):
            rows.append((int(addr,16), int(size,16), path))

def function_bodies(path, text_size):
    output = subprocess.check_output(['mips-linux-gnu-readelf','-Ws',str(path)], text=True)
    text_index = None
    symbols = []
    for line in output.splitlines():
        m = re.match(r'^\s*\d+:\s+([0-9a-fA-F]+)\s+(\d+)\s+(\S+)\s+\S+\s+\S+\s+(\S+)\s+(\S+)', line)
        if not m:
            continue
        addr, size, typ, idx, name = m.groups()
        if typ == 'SECTION' and name == '.text':
            text_index = idx
        symbols.append((int(addr,16), int(size), typ, idx, name))
    if text_index is None:
        return [], []
    fallbacks = {(a,n.removesuffix('.NON_MATCHING')) for a,s,t,i,n in symbols if i==text_index and n.endswith('.NON_MATCHING')}
    found = {}
    excluded = []
    for a,s,t,i,n in symbols:
        if t != 'FUNC' or i != text_index or s == 0:
            continue
        if (a,n) in fallbacks or any(a == x for x,y in fallbacks):
            excluded.append((a,s,n))
            continue
        if a+s>text_size:
            raise ValueError(f'{path}:{n} extends outside linked .text')
        found[(a,s)] = n
    ordered = sorted(found)
    for (a,s),(b,z) in zip(ordered,ordered[1:]):
        if a+s>b:
            raise ValueError(f'{path}: overlapping function bodies')
    return [(s,n) for (a,s),n in found.items()], excluded

project_bytes = project_count = fallback_bytes = fallback_count = 0
library_bytes = library_count = asm_lib_bytes = asm_lib_count = lib_other = 0
project_other = 0
archive = Path('build/lib/libultra/libultra.a')
object_candidates = defaultdict(list)
for p in Path('lib/ultralib/build').rglob('*.o'):
    object_candidates[p.name].append(p)
for addr, size, path in rows:
    if path.startswith('build/src/'):
        source = Path(path).relative_to('build').with_suffix('.c')
        if not source.is_file():
            raise ValueError(f'{path}: linked project object has no C source')
        funcs, excluded = function_bodies(path,size)
        project_bytes += sum(s for s,n in funcs)
        project_count += len(funcs)
        fallback_bytes += sum(s for a,s,n in excluded)
        fallback_count += len(excluded)
    elif 'libultra.a(' in path:
        member = path.split('(')[-1][:-1]
        raw = subprocess.check_output(['mips-linux-gnu-ar','p',str(archive),member])
        candidates = [p for p in object_candidates[member] if p.read_bytes()==raw]
        if not candidates:
            raise ValueError(f'{member}: {candidates}')
        kinds = set()
        for candidate in candidates:
            original = Path('lib/ultralib/src') / str(candidate).split('/src/',1)[1]
            kinds.update(ext for ext in ('.c','.s','.S') if original.with_suffix(ext).exists())
        if len(kinds)!=1:
            raise ValueError(f'{member}: ambiguous source language {kinds}')
        obj = candidates[0]
        rel = str(obj).split('/src/',1)[1]
        source = Path('lib/ultralib/src') / rel
        source_candidates = [source.with_suffix(ext) for ext in ('.c','.s','.S') if source.with_suffix(ext).exists()]
        if len(source_candidates)!=1:
            raise ValueError(f'{member}: {source_candidates}')
        if source_candidates[0].suffix != '.c':
            asm_lib_bytes += size
            asm_lib_count += 1
        else:
            funcs, excluded = function_bodies(obj,size)
            library_bytes += sum(s for s,n in funcs)
            library_count += len(funcs)
            lib_other += size-sum(s for s,n in funcs)

report=json.loads(args.report.read_text())['measures']
total=int(report['total_code'])
standard=int(report['matched_code'])
project_other=standard-project_bytes-library_bytes-asm_lib_bytes-lib_other
result=dict(project_c_bytes=project_bytes, project_c_functions=project_count, fallback_bytes=fallback_bytes,
            fallback_functions=fallback_count, library_c_bytes=library_bytes,library_c_functions=library_count,
            combined_c_bytes=project_bytes+library_bytes, combined_c_percent=(project_bytes+library_bytes)*100/total,
            assembly_library_bytes=asm_lib_bytes,assembly_library_objects=asm_lib_count,
            other_library_bytes=lib_other,other_project_bytes=project_other,
            standard_matched_bytes=standard,total_code_bytes=total)
print(json.dumps(result,indent=2))
