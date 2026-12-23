import unittest

from verify_decomp_delta import removed_fallback_paths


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


if __name__ == "__main__":
    unittest.main()
