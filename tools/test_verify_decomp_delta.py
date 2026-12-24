import unittest

from verify_decomp_delta import merge_removed_fallbacks, merge_seed_paths, removed_fallback_paths


class FallbackDeltaTests(unittest.TestCase):
    def test_deleted_blank_does_not_remove_context_pragma(self):
        diff = '\n'.join(['-#pragma GLOBAL_ASM("removed.s")', '-',
                          ' #pragma GLOBAL_ASM("unchanged.s")'])
        self.assertEqual(removed_fallback_paths(diff), ["removed.s"])

    def test_added_blank_does_not_cancel_removed_pragma(self):
        diff = '\n'.join(['-#pragma GLOBAL_ASM("removed.s")', '+',
                          ' #pragma GLOBAL_ASM("unchanged.s")'])
        self.assertEqual(removed_fallback_paths(diff), ["removed.s"])

    def test_relocated_pragma_is_not_removed(self):
        diff = '-#pragma GLOBAL_ASM("moved.s")\n+  #pragma GLOBAL_ASM("moved.s")'
        self.assertEqual(removed_fallback_paths(diff), [])

    def test_split_baseline_adds_unseen_removed_pragma(self):
        main = '-#pragma GLOBAL_ASM("prior.s")'
        split = '-#pragma GLOBAL_ASM("split.s")'
        self.assertEqual(merge_removed_fallbacks(main, split), ["prior.s", "split.s"])

    def test_seeded_split_includes_initial_matches_without_double_count(self):
        self.assertEqual(merge_seed_paths(["prior.s", "seed.s"], ["seed.s", "seed2.s"]),
                         ["prior.s", "seed.s", "seed2.s"])

    def test_split_baseline_does_not_double_count(self):
        main = '-#pragma GLOBAL_ASM("same.s")'
        split = '-#pragma GLOBAL_ASM("same.s")'
        self.assertEqual(merge_removed_fallbacks(main, split), ["same.s"])


if __name__ == "__main__":
    unittest.main()
