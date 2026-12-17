"""Synthetic tests for the publication and annotation boundary."""
from pathlib import Path
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parent))
import cn_map as m
import cn_tables as t


class TableTests(unittest.TestCase):
    def setUp(self):
        self.steam = ((15, (15, 2), (8,)), 0, 0x300, {8: 0x100})
        self.cn = (self.steam[0], 1, 0x410, {8: 0x220})

    def test_metadata_and_mask_must_agree(self):
        for token in ((15, (15, 9), (8,)), (15, (15, 2), (8, 24))):
            wrong = (token, *self.cn[1:])
            self.assertIsNone(next(t.owners([self.steam], [wrong]))[-1])
        self.assertEqual(next(t.owners([self.steam], [self.cn]))[-1], 0x220)

    def test_duplicate_descriptor_rejected_on_either_side(self):
        for a, b in ((1, 2), (2, 1)):
            self.assertTrue(all(r[-1] is None for r in t.owners([self.steam]*a, [self.cn]*b)))

    def test_shared_entry_rejected_in_both_directions(self):
        self.assertEqual(t.reciprocal([(1, 2), (3, 2), (4, 5), (4, 6), (7, 8), (7, 8)]), {7: 8})

    def test_shared_tail_and_unbounded_index_excluded(self):
        starts = {3: [(3, 12), (90, 100)], 4: [(20, 40), (90, 100)]}
        def observation(site, indexed="0"):
            return dict(siteRVA=str(site), originRVA=str(site-1), indexed=indexed,
                        selector="3", offset=str(site), bits="32", op="read")
        obs = [observation(5), observation(6, "1"), observation(92), observation(20)]
        self.assertEqual(m.field_owners(starts, 0, obs), {3: {(3, 5, 32, "read")}})

    def test_steam_prefix_and_literal_never_take_a_host_name(self):
        fake = dict(rule="tail", name="SKILL_CN_EXCLUSIVE", witnesses="DLL_DuelSkillGetSubTextID")
        self.assertEqual(m.role(fake), "impl_DuelSkillGetSubTextID")
        self.assertEqual(m.role(dict(fake, rule="named-literal", nameId="691")), "card_name_id_691")
        for rule in ("skill-table", "graph", "relocation-window"):
            with self.assertRaises(KeyError):
                m.role(dict(fake, rule=rule))

    def test_inventory_identity_includes_all_chunks(self):
        encoded = b"[[4097,[[4097,4101],[4112,4114]]]]"
        raw = {"0x1": [[1, 4], [16, 2]]}
        t.inventory(raw, 4096, t.digest(encoded))
        with self.assertRaises(ValueError):
            t.inventory({"0x1": [[1, 4]]}, 4096, t.digest(encoded))


if __name__ == "__main__":
    unittest.main()
