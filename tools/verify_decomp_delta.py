#!/usr/bin/env python3
"""Audit newly reconstructed Japanese functions against the linked stock ROM.

Run from the repository root after a checked Japanese ROM build:
    python3 tools/verify_decomp_delta.py BASE_COMMIT

Requires the locally extracted asm, original ROMs, and MIPS binutils. No ROM
data is written or published. This complements, rather than replaces, the
project's progress report and full-ROM checksum tests.
"""
import argparse
from pathlib import Path
import re
import subprocess
import sys


def removed_fallback_paths(diff):
    # Match a pragma on the changed line only. \s includes newlines and
    # can mistake an unchanged context pragma after a deleted blank line
    # for a removed fallback (or the reverse for an added blank line).
    removed = re.findall(r'^-[ \t]*#pragma GLOBAL_ASM\("([^"]+)"\)', diff, re.M)
    added = set(re.findall(r'^\+[ \t]*#pragma GLOBAL_ASM\("([^"]+)"\)', diff, re.M))
    return [path for path in removed if path not in added]


# Explicit, independently verified extraction baselines. A newly
# split C unit did not exist in old source diffs, so an aggregate audit from
# before its split must additionally compare the unit against its full-ASM
# fallback baseline. Seeded splits require their initial C bodies to be audited
# explicitly as well. No existing check or progress calculation is relaxed.
SPLIT_BASELINES = (
    ("00e834813b3a6f37d29157c56d840e3c3a401eb2", "src/overlays/other_ovl/ovl__007E4130/ovl__007E4130.c"),
    ("922c8dcdee46ba887319d5e507cd905bc758d40a", "src/overlays/other_ovl/ovl__007E3990/ovl__007E3990.c"),
    ("2d8e71a53b39f591b49237948d283e9359523352", "src/overlays/other_ovl/ovl__007E3170/ovl__007E3170.c"),
    ("7cf305e6319e2c222ea2fa11b00ae0595bb7333a", "src/overlays/other_ovl/ovl__007E2440/ovl__007E2440.c"),
    ("73ece28eb521127d3b8b1e81581a6ec8493c3967", "src/overlays/other_ovl/ovl__007E18F0/ovl__007E18F0.c"),
    ("5221e28c0125060a744e6cef11d407ced70ad26e", "src/overlays/other_ovl/ovl__007E08D0/ovl__007E08D0.c"),
    ("6c73651fdda294ebcb4eb5b872c3339a4a5e636d", "src/overlays/other_ovl/ovl__00814FA0/ovl__00814FA0.c"),
    ("336ef2ceb571869bf6c5ba7945879ded1c64eaf5", "src/overlays/other_ovl/ovl__008108C0/ovl__008108C0.c"),
    ("bb65ae2e4eacff5d1b5b02f416bf2b495036eb41", "src/overlays/other_ovl/ovl__009591D0/ovl__009591D0.c"),
    ("497ce9012fe0d014bc3cb13c94171c18b648bc47", "src/overlays/other_ovl/ovl__00828C50/ovl__00828C50.c"),
    ("9085647f486b131de82132cada0bd77a0832dca2", "src/overlays/other_ovl/ovl__007DF180/ovl__007DF180.c"),
    ("198da6550dc794a450474fdc38ca5140b7201830", "src/overlays/other_ovl/ovl__008F2430/ovl__008F2430.c"),
    ("198da6550dc794a450474fdc38ca5140b7201830", "src/overlays/other_ovl/ovl__008F4DC0/ovl__008F4DC0.c"),
    ("198da6550dc794a450474fdc38ca5140b7201830", "src/overlays/other_ovl/ovl__008F6320/ovl__008F6320.c"),
    ("198da6550dc794a450474fdc38ca5140b7201830", "src/overlays/other_ovl/ovl__008F9650/ovl__008F9650.c"),
    ("198da6550dc794a450474fdc38ca5140b7201830", "src/overlays/other_ovl/ovl__008F9D20/ovl__008F9D20.c"),
    ("198da6550dc794a450474fdc38ca5140b7201830", "src/overlays/other_ovl/ovl__008FA340/ovl__008FA340.c"),
    ("198da6550dc794a450474fdc38ca5140b7201830", "src/overlays/other_ovl/ovl__008FEE80/ovl__008FEE80.c"),
    ("198da6550dc794a450474fdc38ca5140b7201830", "src/overlays/other_ovl/ovl__00911E60/ovl__00911E60.c"),
    ("198da6550dc794a450474fdc38ca5140b7201830", "src/overlays/other_ovl/ovl__0092A490/ovl__0092A490.c"),
    ("7dce010cfd90ad478d93df9662283183c369fb76", "src/overlays/other_ovl/ovl__00815B70/ovl__00815B70.c"),
    ("d2098caa96e9ba4e95455c43a271d10268cb6da4", "src/overlays/other_ovl/ovl__0081D9D0/ovl__0081D9D0.c"),
    ("9e8c61e359374b933cbcadf9ee722c37098400e3", "src/overlays/other_ovl/ovl__0093C0D0/ovl__0093C0D0.c"),
    ("9e8c61e359374b933cbcadf9ee722c37098400e3", "src/overlays/other_ovl/ovl__0093C5D0/ovl__0093C5D0.c"),
    ("9e8c61e359374b933cbcadf9ee722c37098400e3", "src/overlays/other_ovl/ovl__0093CAD0/ovl__0093CAD0.c"),
    ("9e8c61e359374b933cbcadf9ee722c37098400e3", "src/overlays/other_ovl/ovl__0093CFD0/ovl__0093CFD0.c"),
    ("9e8c61e359374b933cbcadf9ee722c37098400e3", "src/overlays/other_ovl/ovl__0093D700/ovl__0093D700.c"),
    ("9e8c61e359374b933cbcadf9ee722c37098400e3", "src/overlays/other_ovl/ovl__0093DC00/ovl__0093DC00.c"),
    ("9e8c61e359374b933cbcadf9ee722c37098400e3", "src/overlays/other_ovl/ovl__0093E100/ovl__0093E100.c"),
    ("9e8c61e359374b933cbcadf9ee722c37098400e3", "src/overlays/other_ovl/ovl__0093E600/ovl__0093E600.c"),
    ("9e8c61e359374b933cbcadf9ee722c37098400e3", "src/overlays/other_ovl/ovl__0093EB00/ovl__0093EB00.c"),
    ("9e8c61e359374b933cbcadf9ee722c37098400e3", "src/overlays/other_ovl/ovl__00962800/ovl__00962800.c"),
    ("9e8c61e359374b933cbcadf9ee722c37098400e3", "src/overlays/other_ovl/ovl__00908240/ovl__00908240.c"),
    ("9e8c61e359374b933cbcadf9ee722c37098400e3", "src/overlays/other_ovl/ovl__009096E0/ovl__009096E0.c"),
    ("9e8c61e359374b933cbcadf9ee722c37098400e3", "src/overlays/other_ovl/ovl__0090C9D0/ovl__0090C9D0.c"),
    ("9e8c61e359374b933cbcadf9ee722c37098400e3", "src/overlays/other_ovl/ovl__00914540/ovl__00914540.c"),
    ("9e8c61e359374b933cbcadf9ee722c37098400e3", "src/overlays/other_ovl/ovl__00929E80/ovl__00929E80.c"),
    ("9e8c61e359374b933cbcadf9ee722c37098400e3", "src/overlays/other_ovl/ovl__0092A2A0/ovl__0092A2A0.c"),
    ("9e8c61e359374b933cbcadf9ee722c37098400e3", "src/overlays/other_ovl/ovl__0092A730/ovl__0092A730.c"),
    ("9e8c61e359374b933cbcadf9ee722c37098400e3", "src/overlays/other_ovl/ovl__0092B560/ovl__0092B560.c"),
    ("9e8c61e359374b933cbcadf9ee722c37098400e3", "src/overlays/other_ovl/ovl__0092C230/ovl__0092C230.c"),
    ("9e8c61e359374b933cbcadf9ee722c37098400e3", "src/overlays/other_ovl/ovl__0092C3B0/ovl__0092C3B0.c"),
    ("9e8c61e359374b933cbcadf9ee722c37098400e3", "src/overlays/other_ovl/ovl__00906B80/ovl__00906B80.c"),
    ("9e8c61e359374b933cbcadf9ee722c37098400e3", "src/overlays/other_ovl/ovl__00907790/ovl__00907790.c"),
    ("9e8c61e359374b933cbcadf9ee722c37098400e3", "src/overlays/other_ovl/ovl__009178A0/ovl__009178A0.c"),
    ("9e8c61e359374b933cbcadf9ee722c37098400e3", "src/overlays/other_ovl/ovl__0091E8E0/ovl__0091E8E0.c"),
    ("9e8c61e359374b933cbcadf9ee722c37098400e3", "src/overlays/other_ovl/ovl__0092C4C0/ovl__0092C4C0.c"),
    ("9e8c61e359374b933cbcadf9ee722c37098400e3", "src/overlays/other_ovl/ovl__0092F040/ovl__0092F040.c"),
    ("9e8c61e359374b933cbcadf9ee722c37098400e3", "src/overlays/other_ovl/ovl__0092F3D0/ovl__0092F3D0.c"),
    ("9e8c61e359374b933cbcadf9ee722c37098400e3", "src/overlays/other_ovl/ovl__0092F760/ovl__0092F760.c"),
    ("9e8c61e359374b933cbcadf9ee722c37098400e3", "src/overlays/other_ovl/ovl__0092FAF0/ovl__0092FAF0.c"),
    ("9e8c61e359374b933cbcadf9ee722c37098400e3", "src/overlays/other_ovl/ovl__00930210/ovl__00930210.c"),
    ("9e8c61e359374b933cbcadf9ee722c37098400e3", "src/overlays/other_ovl/ovl__00930B70/ovl__00930B70.c"),
    ("9e8c61e359374b933cbcadf9ee722c37098400e3", "src/overlays/other_ovl/ovl__00931290/ovl__00931290.c"),
    ("9e8c61e359374b933cbcadf9ee722c37098400e3", "src/overlays/other_ovl/ovl__00931620/ovl__00931620.c"),
    ("9e8c61e359374b933cbcadf9ee722c37098400e3", "src/overlays/other_ovl/ovl__009319B0/ovl__009319B0.c"),
    ("9e8c61e359374b933cbcadf9ee722c37098400e3", "src/overlays/other_ovl/ovl__00957410/ovl__00957410.c"),
    ("9e8c61e359374b933cbcadf9ee722c37098400e3", "src/overlays/other_ovl/ovl__009577A0/ovl__009577A0.c"),
    ("9e8c61e359374b933cbcadf9ee722c37098400e3", "src/overlays/other_ovl/ovl__00968DD0/ovl__00968DD0.c"),
    ("9e8c61e359374b933cbcadf9ee722c37098400e3", "src/overlays/other_ovl/ovl__0096FAE0/ovl__0096FAE0.c"),
    ("9e8c61e359374b933cbcadf9ee722c37098400e3", "src/overlays/other_ovl/ovl__0096FE70/ovl__0096FE70.c"),
    ("a5b7358b5479ec66f01e3002d455e2e421e61d9c", "src/overlays/other_ovl/ovl__00908580/ovl__00908580.c"),
    ("a5b7358b5479ec66f01e3002d455e2e421e61d9c", "src/overlays/other_ovl/ovl__0090A040/ovl__0090A040.c"),
    ("a5b7358b5479ec66f01e3002d455e2e421e61d9c", "src/overlays/other_ovl/ovl__0090AE20/ovl__0090AE20.c"),
    ("a5b7358b5479ec66f01e3002d455e2e421e61d9c", "src/overlays/other_ovl/ovl__0090B610/ovl__0090B610.c"),
    ("a5b7358b5479ec66f01e3002d455e2e421e61d9c", "src/overlays/other_ovl/ovl__0090BCE0/ovl__0090BCE0.c"),
    ("a5b7358b5479ec66f01e3002d455e2e421e61d9c", "src/overlays/other_ovl/ovl__00913B80/ovl__00913B80.c"),
    ("a5b7358b5479ec66f01e3002d455e2e421e61d9c", "src/overlays/other_ovl/ovl__00914140/ovl__00914140.c"),
    ("a5b7358b5479ec66f01e3002d455e2e421e61d9c", "src/overlays/other_ovl/ovl__00917510/ovl__00917510.c"),
    ("552cf174d16091c007ac0f8ce528e4b24c2a750b", "src/overlays/other_ovl/ovl__0091BF30/ovl__0091BF30.c"),
    ("552cf174d16091c007ac0f8ce528e4b24c2a750b", "src/overlays/other_ovl/ovl__009031F0/ovl__009031F0.c"),
    ("552cf174d16091c007ac0f8ce528e4b24c2a750b", "src/overlays/other_ovl/ovl__008F5A80/ovl__008F5A80.c"),
    ("552cf174d16091c007ac0f8ce528e4b24c2a750b", "src/overlays/other_ovl/ovl__008F42E0/ovl__008F42E0.c"),
    ("552cf174d16091c007ac0f8ce528e4b24c2a750b", "src/overlays/other_ovl/ovl__008F17C0/ovl__008F17C0.c"),
    ("e02937a3bc4faaa8c08035f6c2e49176861bd086", "src/overlays/other_ovl/ovl__00909B60/ovl__00909B60.c"),
    ("e02937a3bc4faaa8c08035f6c2e49176861bd086", "src/overlays/other_ovl/ovl__00913000/ovl__00913000.c"),
    ("e02937a3bc4faaa8c08035f6c2e49176861bd086", "src/overlays/other_ovl/ovl__00914CE0/ovl__00914CE0.c"),
    ("e02937a3bc4faaa8c08035f6c2e49176861bd086", "src/overlays/other_ovl/ovl__00917180/ovl__00917180.c"),
    ("e02937a3bc4faaa8c08035f6c2e49176861bd086", "src/overlays/other_ovl/ovl__0092EC40/ovl__0092EC40.c"),
    ("7c538a9daaf34ef4e0f553b50c2b3a7f054dfc5a", "src/overlays/other_ovl/ovl__00902810/ovl__00902810.c"),
    ("7c538a9daaf34ef4e0f553b50c2b3a7f054dfc5a", "src/overlays/other_ovl/ovl__00902120/ovl__00902120.c"),
    ("7c538a9daaf34ef4e0f553b50c2b3a7f054dfc5a", "src/overlays/other_ovl/ovl__0091DF10/ovl__0091DF10.c"),
    ("efd7c686de5cc0ee44f01cbc5c2d6eca961fdf3a", "src/overlays/other_ovl/ovl__00824500/ovl__00824500.c"),
    ("18b71ed7d3a8dded91d1e6ea5fe87f06c43a8e3a", "src/code/6ECD90.c"),
    ("18b71ed7d3a8dded91d1e6ea5fe87f06c43a8e3a", "src/code/6FB340.c"),
    ("5178bded6f8ef3730f41c5551e4083f444d967b8", "src/code/speed_meter.c"),
    ("e0126e35b21f8299678ed6a2d1d1d9dde5de4963", "src/code/6A3340.c"),
    ("d6b91727801d3e44fea5172ea550c9eb4e798ccc", "src/code/69E2C0.c"),
    ("1a5f0bc540d76e63f083bf4533c57ec0458ae900", "src/code/6EFC20.c"),
    ("a2a52ee1d57c277acf2744722803db75e4643bcd", "src/code/6E3240.c"),
    ("5758ea4c48beb43c3b4c0f937d5e115acc2565b0", "src/code/6C97F0.c"),
    ("f4d61ec94701bfc6a97d959ef11e95904cc0a394", "src/code/6D44F0.c"),
    ("97a062daabeeb3210581822328710e147d62b5d1", "src/code/6A5B00.c"),
    ("d7d2d26b4749745a760660d6715ca0ab79f3faea", "src/code/padmgr.c"),
    ("55816addaaa182b41e33a421396e06914e6f5211", "src/code/6B8F20.c"),
    ("75d1f32931d389edb8bf0f45c65e43ed2c9e0847", "src/code/m_field_make.c"),
    ("35484b00b7ea3091255f8385d88a47e672ac7809", "src/code/6DA460.c"),
    ("2df7d68868955b667904983d456c091b29c1441f", "src/code/683030.c"),
    ("8991ba4009250f85da732ed3e47b4d233ba5aec5", "src/code/6A0DE0.c"),
    ("40ba8c54d8bcfaff91d69a8e08d87b175d2de11e", "src/code/6DE300.c"),
    ("1af79dbd93e088192439fb5aae7520862d39c470", "src/code/6B3DC0.c"),
    ("dbb8dd320a8326cdb808fe3180faa06fb80bd081", "src/overlays/submenu/inventory_ovl/m_inventory_ovl.c"),
    ("4703c57f68ce4d5c9034aa1ce37b3f2d5fe84e8d", "src/overlays/submenu/hand_ovl/m_hand_ovl.c"),
    ("4703c57f68ce4d5c9034aa1ce37b3f2d5fe84e8d", "src/overlays/submenu/tag_ovl/m_tag_ovl.c"),
    ("14effdd2152e1ce2b786bd2c4898d10f50e1355d", "src/code/m_shop_core.c"),
    ("14effdd2152e1ce2b786bd2c4898d10f50e1355d", "src/code/m_shop_tail.c"),
    ("e0f02b0f057c2f353fe930f8793133544b467ed1", "src/overlays/submenu/catalog_ovl/m_catalog_ovl.c"),
    ("e0f02b0f057c2f353fe930f8793133544b467ed1", "src/overlays/submenu/haniwaPortrait_ovl/m_haniwaPortrait_ovl.c"),
    ("dc3e3cdc383447f580f0ffbd9d8ec32ceb31d73d", "src/overlays/other_ovl/m_all_grow_ovl/m_all_grow_ovl.c"),
    ("39ec6f60cb13ab823e225bce081f4f7f9426941d", "src/code/m_handbill.c"),
    ("5ad1536e53240ac7b8c35ba778c0ab1ced17d879", "src/code/m_field_assessment.c"),
    ("5ad1536e53240ac7b8c35ba778c0ab1ced17d879", "src/code/m_home.c"),
    ("5ad1536e53240ac7b8c35ba778c0ab1ced17d879", "src/code/m_house.c"),

    ("167ea3166c6152d993e6f3f991f3b9c4cd207f06", "src/overlays/other_ovl/m_random_field_ovl/m_random_field_ovl.c"),
    ("0a8936485e07b4969b6c4a90ccc4aee8c664a420", "src/overlays/submenu/board_ovl/m_board_ovl.c"),
    ("df41707d6e9d6776cce1c5561d4e84d297caf622", "src/code/m_flashrom.c"),
    ("14f040d25011fe2c6970e2b60793af98af4835f3", "src/code/evw_anime.c"),
    ("5f6b9d570d1a4c51bdde4c84d7af59b1adad9df7", "src/code/6D9D80.c"),
    ("c820845f91e2a72f0d5ea9ceaf4c687a0836342e", "src/code/m_player_lib.c"),
    ("48b09d9790b058b93dcd94f95f90b34deaea80c7", "src/code/sys_math3d.c"),
    ("17ab16e692d2f20726f276e338b86bdab74ecaf5", "src/code/m_collision_bg.c"),
    ("3acf1a35b6f50829a3d1eaf11c2cf29dc053756e", "src/overlays/submenu/ovl__00797A50/ovl__00797A50.c"),
    ("3acf1a35b6f50829a3d1eaf11c2cf29dc053756e", "src/overlays/submenu/ovl__00789B60/ovl__00789B60.c"),
    ("3acf1a35b6f50829a3d1eaf11c2cf29dc053756e", "src/overlays/submenu/ovl__0078A560/ovl__0078A560.c"),
    ("3acf1a35b6f50829a3d1eaf11c2cf29dc053756e", "src/overlays/submenu/ovl__00792700/ovl__00792700.c"),
    ("3c3bb4a478b4ba4ad36558abca7ac2286666a917", "src/overlays/submenu/ovl__0078AE30/ovl__0078AE30.c"),
    ("3c3bb4a478b4ba4ad36558abca7ac2286666a917", "src/overlays/submenu/ovl__00794380/ovl__00794380.c"),
    ("3c3bb4a478b4ba4ad36558abca7ac2286666a917", "src/overlays/submenu/ovl__00799580/ovl__00799580.c"),
    ("3c3bb4a478b4ba4ad36558abca7ac2286666a917", "src/overlays/submenu/ovl__0079A290/ovl__0079A290.c"),
    ("3c3bb4a478b4ba4ad36558abca7ac2286666a917", "src/overlays/submenu/ovl__0079B120/ovl__0079B120.c"),
    ("3c3bb4a478b4ba4ad36558abca7ac2286666a917", "src/overlays/submenu/ovl__0079C020/ovl__0079C020.c"),
    ("3c3bb4a478b4ba4ad36558abca7ac2286666a917", "src/overlays/submenu/ovl__0079DA50/ovl__0079DA50.c"),
    ("3c3bb4a478b4ba4ad36558abca7ac2286666a917", "src/overlays/submenu/ovl__0079E430/ovl__0079E430.c"),
    ("3c3bb4a478b4ba4ad36558abca7ac2286666a917", "src/overlays/submenu/ovl__0079F810/ovl__0079F810.c"),
    ("3c3bb4a478b4ba4ad36558abca7ac2286666a917", "src/overlays/submenu/ovl__007A10E0/ovl__007A10E0.c"),
)


# These native switch bodies were required to build the newly split unit:
# the original sparse jump table could not be handled by asm-processor.
# The split adds C for just these two functions, not the other fallbacks.
SPLIT_SEEDS = {
    "17ab16e692d2f20726f276e338b86bdab74ecaf5": (
        "asm/jp/nonmatchings/code/m_collision_bg/func_80072880_jp.s",
        "asm/jp/nonmatchings/code/m_collision_bg/func_800728B4_jp.s",
    ),
}


def merge_seed_paths(removed, seeds):
    return list(dict.fromkeys([*removed, *seeds]))


def merge_removed_fallbacks(*diffs):
    return list(dict.fromkeys(path for diff in diffs for path in removed_fallback_paths(diff)))


def is_ancestor(base, later):
    result = subprocess.run(["git", "merge-base", "--is-ancestor", base, later])
    if result.returncode not in (0, 1):
        raise RuntimeError(f"Cannot verify history for {base} and {later}")
    return result.returncode == 0


def audit(base):
    diff = subprocess.check_output(
        ["git", "diff", "--no-ext-diff", base, "--", "src"], text=True
    )
    supplemental_diffs = []
    seed_paths = []
    for split, unit in SPLIT_BASELINES:
        if is_ancestor(base, split) and base != split:
            if not is_ancestor(split, "HEAD"):
                raise RuntimeError(f"Missing verified split baseline {split}")
            seed_paths.extend(SPLIT_SEEDS.get(split, ()))
            supplemental_diffs.append(subprocess.check_output(
                ["git", "diff", "--no-ext-diff", split, "--", unit], text=True
            ))
    removed = merge_seed_paths(merge_removed_fallbacks(diff, *supplemental_diffs), seed_paths)
    nm = subprocess.check_output(
        ["mips-linux-gnu-nm", "-S", "build/animalforest-jp.elf"], text=True
    )
    symbols = {}
    names = set()
    for line in nm.splitlines():
        if line.split():
            names.add(line.split()[-1])
        match = re.fullmatch(r"([0-9a-fA-F]+) ([0-9a-fA-F]+) [Tt] (\S+)", line)
        if match:
            symbols[match[3]] = (int(match[1], 16), int(match[2], 16))

    stock = Path("baseroms/jp/baserom-decompressed.z64").read_bytes()
    rom = Path("build/animalforest-jp.z64").read_bytes()
    problems = []
    count = total = 0
    for path in removed:
        original = Path(path).read_text()
        name = Path(path).stem
        # Exclude separate late rodata and trailing alignment padding.
        start = "glabel " + name + "\n"
        end = "endlabel " + name
        if start not in original or end not in original:
            problems.append((name, "no original function boundaries"))
            continue
        body = original.split(start, 1)[1].split(end, 1)[0]
        entries = re.findall(
            r"^\s*/\* ([0-9a-fA-F]+) ([0-9a-fA-F]+) ([0-9a-fA-F]{8}) \*/",
            body, re.M
        )
        if not entries:
            problems.append((name, "no original instruction comments"))
            continue
        offset, address = (int(value, 16) for value in entries[0][:2])
        code = b"".join(bytes.fromhex(entry[2]) for entry in entries)
        if any(
            int(entry[0], 16) != offset + 4 * i
            or int(entry[1], 16) != address + 4 * i
            for i, entry in enumerate(entries)
        ):
            problems.append((name, "noncontiguous original instructions"))
            continue
        if symbols.get(name) != (address, len(code)):
            problems.append((name, "linked symbol address or size differs"))
            continue
        if name + ".NON_MATCHING" in names:
            problems.append((name, "assembly fallback marker remains"))
            continue
        if stock[offset:offset + len(code)] != code or rom[offset:offset + len(code)] != code:
            problems.append((name, "ROM instruction bytes differ"))
            continue
        count += 1
        total += len(code)

    raw_asm = len(re.findall(r"^\+.*\b(?:asm|__asm__|__asm)\s*\(", diff, re.M))
    decompressed_match = stock == rom
    compressed_match = (
        Path("baseroms/jp/baserom.z64").read_bytes()
        == Path("build/animalforest-jp-compressed.z64").read_bytes()
    )
    print(f"Removed ASM stubs: {len(removed)}; verified: {count}; instruction bytes: {total}")
    print(f"Exceptions: {len(problems)}; added inline-assembly expressions: {raw_asm}")
    for name, reason in problems:
        print(f"  {name}: {reason}")
    print(f"Full decompressed ROM exact: {decompressed_match}")
    print(f"Full compressed ROM exact: {compressed_match}")
    return not problems and not raw_asm and decompressed_match and compressed_match


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("base", help="Git revision before the source changes")
    sys.exit(0 if audit(parser.parse_args().base) else 1)
