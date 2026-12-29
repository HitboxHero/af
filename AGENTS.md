# Animal Forest N64 matching decompilation: agent rules

These rules apply to all agents working in this repository. The original Japanese N64 binary is the authority for matching. Keep localization and enhancement experiments separate.

## Required workflow

1. Work in small batches: one file or one family of similar functions.
2. Use the GameCube code as a first draft and hint, never as proof. The N64 assembly decides.
3. After a few failed attempts, log the function in [research/blocked-candidates.md](research/blocked-candidates.md) and move on (at least until we go through functions again). Record the native address, attempted approaches, observed mismatch, and what fresh evidence would justify reopening it. Keep the original assembly fallback; do not repeatedly try unchanged variants.
4. Do matching and renaming in separate commits. Write matching C against existing native symbols first; only after that batch independently passes, rename in a separate commit when justified by native evidence. Renaming is not matching progress. Rebuild and verify a rename separately.
5. Before committing, do a checked Japanese ROM build, then run `python3 tools/verify_decomp_delta.py BASE_COMMIT`, using the commit where the batch started. If either fails, do not count the batch as done. Record the actual base commit before starting, verify the original decompressed and compressed ROMs byte-for-byte, and require zero verification exceptions or added inline assembly. Neutral extraction is a separate zero-credit batch, not a substitute for matching verification.
6. Never change checksums or verification tools to make a failure pass. Do not weaken checks, alter matching metrics, use fabricated C or artificial padding, or suppress newly introduced ABI warnings. If a neutral split legitimately needs verifier baseline registration, do that as separate documented infrastructure work before the matching batch, with exact ROM verification and no matching credit.
7. Push, then report what matched, what was renamed, what's uncertain, and the actual check results. Verify the remote head and distinguish the standard progress metric from conservative matched C-body bytes.

Keep code readable and use known native types and conventions. No fabricated semantic names; record uncertainty and revisit when the surrounding subsystem provides evidence. Maintain existing full-audit cadence of once or twice per day, with lightweight checked builds and delta verification for every batch. Do not publish commercial ROMs, extracted assets or private reference material.
