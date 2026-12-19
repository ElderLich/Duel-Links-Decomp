#!/usr/bin/env python3
"""Freshly rebuild the entire enrolled scope; publish only an all-passing ledger.

Public validation is consistency checking, not an independent native match.
Full compiler receipts and the latest-attempt state remain private in Results.
"""
from __future__ import annotations

import argparse
from datetime import date, datetime, timezone
import hashlib
import importlib.util
import json
from pathlib import Path, PurePosixPath
import re
import subprocess
import sys
import uuid

ROOT = Path(__file__).resolve().parents[2]
SHA = re.compile(r"[0-9a-f]{64}\Z")
IDENTIFIER = re.compile(r"[A-Za-z0-9_:.+-]{1,160}\Z")
BINDINGS = {"scope": "config/scope.json", "targets": "config/targets.json",
            "matcher": "Tools/Matching/build_and_match.py", "integrator": "Tools/Matching/integrate.py",
            "enroller": "Tools/Matching/enroll.py",
            "exporter": "Tools/export_dashboard.py", "progress_exporter": "Tools/export_progress.py",
            "research": "config/research.json"}
UNIT_FIELDS = {"id", "name", "target", "original_rva", "body_bytes", "body_sha256", "boundary", "source", "recipe",
               "recipe_template", "first_recorded_date", "date_basis", "acceptance_evidence", "contributor", "model"}
PUBLIC_UNIT_FIELDS = (UNIT_FIELDS - {"recipe", "recipe_template"}) | {"status", "target_sha256", "recipe_id", "inputs", "recipe_binding",
                     "tools", "toolchain_files", "dependency_manifest_sha256", "receipt_sha256"}


class IntegrationError(ValueError):
    pass


def canonical(data):
    return json.dumps(data, sort_keys=True, ensure_ascii=False, separators=(",", ":")).encode("utf-8")


def digest(data):
    return hashlib.sha256(data).hexdigest()


def read(path):
    def pairs(items):
        result = {}
        for key, value in items:
            if key in result:
                raise IntegrationError(f"Duplicate JSON key: {key}")
            result[key] = value
        return result
    return json.loads(Path(path).read_text(encoding="utf-8-sig"), object_pairs_hook=pairs)


def write(path, data):
    path.parent.mkdir(parents=True, exist_ok=True)
    temporary = path.with_name(path.name + ".tmp")
    temporary.write_text(json.dumps(data, indent=2, ensure_ascii=False) + "\n", encoding="utf-8", newline="\n")
    temporary.replace(path)


def checked_hash(value):
    if not isinstance(value, str) or not SHA.fullmatch(value):
        raise IntegrationError("Expected a SHA256 digest")
    return value


def positive(value):
    if type(value) is not int or value <= 0:
        raise IntegrationError("Expected a positive integer")
    return value


def relative_file(root, value):
    if (not isinstance(value, str) or not re.fullmatch(r"[A-Za-z0-9_./ -]+", value)
            or any(part in {"", ".", ".."} for part in value.split("/"))
            or PurePosixPath(value).is_absolute()):
        raise IntegrationError("Expected a repository-relative path")
    path = (root / value).resolve()
    if not path.is_relative_to(root.resolve()):
        raise IntegrationError("Repository path escapes the checkout")
    return path


def file_identity(root, value):
    data = relative_file(root, value).read_bytes()
    return {"path": value, "sha256": digest(data), "bytes": len(data)}


def source_name(root, raw):
    path = Path(raw)
    value = path.resolve().relative_to(root.resolve()).as_posix() if path.is_absolute() else raw
    relative_file(root, value)
    if PurePosixPath(value).parts[0] not in {"Source", "include"} or PurePosixPath(value).suffix not in {".c", ".cc", ".cpp", ".cxx", ".h", ".hpp"}:
        raise IntegrationError("Input is not a public source/header")
    return value


def recipe_shape(recipe):
    """Machine-local executable paths are the sole permitted template difference."""
    result = json.loads(json.dumps(recipe))
    result["tools"] = {name: {"sha256": checked_hash(tool["sha256"])} for name, tool in sorted(recipe["tools"].items())}
    result["toolchainFiles"] = [{"name": str(item["path"]).replace("\\", "/").rsplit("/", 1)[-1],
                                 "sha256": checked_hash(item["sha256"])} for item in recipe.get("toolchainFiles", [])]
    return result


def report_targets(config):
    """Keep archived targets in every full regression run, outside current progress."""
    return set(config) - {"steam-current", "steam-previous"} if "steam-27397970" in config else set(config)


def check_ranges(units):
    ends = {}
    for unit in sorted(units, key=lambda u: (u["target"], int(u["original_rva"], 16))):
        start = int(unit["original_rva"], 16)
        if start < ends.get(unit["target"], 0):
            raise IntegrationError("Enrolled units overlap or double-count one target range")
        ends[unit["target"]] = start + unit["body_bytes"]


ACTIVATION = "activation-pair-x64-v1"
POSITION = "position-table-x64-v1"
REGISTRY = "registry-condition-x64-v1"
SELECTION = "selection-condition-x64-v1"
CONTEXT = "activation-context-x64-v1"
SELECTION_KEY = "selection-key-x64-v1"
CHAIN = "chain-id-x64-v1"
COLUMN = "position-column-x64-v1"
COLUMN_HELPER = "position-column-helper-x64-v1"
SCORE_COMPLEMENT = "score-complement-x64-v1"
TUNER = "tuner-count-x64-v1"
TUNER_MODE = "tuner-mode-x64-v1"
# Each accepted profile binds both the recipe stem and the normalized toolchain shape.
STEAM_LEAVES = {
    "grave-visit-filter-7642-x64-v1": ("filter_visit_row7642",
        "aa6a0d7c90a6f0cdc6b9206b4dd4f7aafc32cacde0f8361eb19a3b896586a5b4"),
    "choice-output-x64-v1": ("initialize_choice_output",
        "22c561ecbd105082b7b276fa4ac52cab0c9eaee54232c69f49940bdac3e6bba4"),
    "card-class-x64-v1": ("classify_card",
        "647df233398a77871ae834ef8ba1e4fe3ad198b80dff82917aada4cc536b8b2a"),
    "opponent-event-seven-x64-v1": ("accepts_opponent_event_seven",
        "992c2c54aaa0977668ef4bd1846dc27d3b48379b7bd497d559596bb31a79b009"),
    "admission-code-x64-v1": ("admission_code",
        "abb9fe0d2f6f04fa9d3392fc4e0f6da2c02a78a304d55ccaf37a1e0f8b9b202d"),
    "zero-admission-x64-v1": ("zero_admission",
        "5664f1ac30892a82a8c1f8cada3a15ce59493b6a5bc78f0afe184bf02715a413"),
    "matches-event-four-x64-v1": ("matches_event_four",
        "b7e750e32f7db14726017e3fc0f6a6680a5593cc1f033d1feaabe503a7defcdd"),
    "different-selection-key-x64-v1": ("different_selection_key",
        "4156fa5b749370c87a3506dd1277a36b35cb382318bc7cddd05107b23d038dd7"),
}
CARD_SEARCH = "card-search-x64-v1"
RECURSIVE_FILTER = "recursive-filter-x64-v1"
SIDE_POSITION = "side-position-x64-v1"
OPTION_LINKED = "option-linked-x64-v1"
OPTION_VALUE = "option-value-x64-v1"
MASK = "mask-queries-x64-v1"
PROPERTY = "record-property-bits-x64-v1"
FLAG_INDEX = "record-flag-index-x64-v1"
FLAG = "record-flag-checks-x64-v1"
GROUP = "record-group-checks-x64-v1"
FIELD_ID = "field-id-x64-v1"
SKILL_RANGE = "skill-range-x64-v1"
OPTION_SEVENTH = "option-seventh-x64-v1"
POSITION_SCORE = "position-score-x64-v1"
LEAF = "leaf-return-u32"
STANDARD_ANCHORS = {"pe-export", "pe-unwind", "elf-function-symbol"}


def validate_callbacks(root, units, targets):
    """Each reviewed table is inseparable from its target and one distinct recipe."""
    for boundary in (ACTIVATION, POSITION, REGISTRY, SELECTION, CONTEXT, SELECTION_KEY, CHAIN, COLUMN, COLUMN_HELPER, SCORE_COMPLEMENT, TUNER, TUNER_MODE, CARD_SEARCH, RECURSIVE_FILTER, SIDE_POSITION, OPTION_LINKED, OPTION_VALUE, MASK, PROPERTY, GROUP, FLAG, FLAG_INDEX, FIELD_ID, SKILL_RANGE, OPTION_SEVENTH, POSITION_SCORE, *STEAM_LEAVES):
        group = [unit for unit in units if unit["boundary"] == boundary]
        if not group:
            continue
        if any(u["boundary"] != boundary and u["recipe"] == group[0]["recipe"] for u in units):
            raise IntegrationError("A callback recipe cannot mix boundary rules")
        verify_callback_group(root, group, targets, boundary)


def verify_callback_group(root, callbacks, targets, boundary):
    gate = load_gate(root)
    if boundary in STEAM_LEAVES:
        manifest = gate.reviewed_leaf_manifest(boundary)
    else:
        manifest = {ACTIVATION: gate.activation_manifest, POSITION: gate.position_manifest,
                    REGISTRY: gate.registry_manifest, SELECTION: gate.selection_manifest,
                    CONTEXT: gate.context_manifest, SELECTION_KEY: gate.selection_key_manifest,
                    CHAIN: gate.chain_manifest, COLUMN: gate.column_manifest,
                    COLUMN_HELPER: gate.column_helper_manifest,
                    SCORE_COMPLEMENT: gate.score_complement_manifest,
                    TUNER: gate.tuner_manifest,
                    TUNER_MODE: gate.tuner_mode_manifest,
                    CARD_SEARCH: gate.card_search_manifest,
                    RECURSIVE_FILTER: gate.recursive_filter_manifest,
                    SIDE_POSITION: gate.side_position_manifest,
                    OPTION_LINKED: gate.option_linked_manifest,
                    OPTION_VALUE: gate.option_value_manifest,
                    MASK: gate.mask_manifest,
                    PROPERTY: gate.property_manifest,
                    GROUP: gate.group_manifest,
                    FLAG: gate.flag_manifest,
                    FLAG_INDEX: gate.flag_index_manifest,
                    FIELD_ID: gate.field_id_manifest, SKILL_RANGE: gate.skill_range_manifest,
                    OPTION_SEVENTH: gate.option_seventh_manifest,
                    POSITION_SCORE: gate.position_score_manifest}[boundary]()
    expected = {(f["name"], f["original"]["rva"], f["original"]["size"]) for f in manifest}
    actual = {(u["name"], u["original_rva"], u["body_bytes"]) for u in callbacks}
    recipes = {(u["recipe"], u["recipe_template"]) for u in callbacks}
    target = targets.get(gate.ACTIVATION_TARGET, {})
    if (len(callbacks) != len(manifest) or expected != actual or len(recipes) != 1
            or target.get("sha256") != gate.ACTIVATION_SHA256 or target.get("bytes") != gate.ACTIVATION_BYTES
            or any(u["target"] != gate.ACTIVATION_TARGET for u in callbacks)):
        raise IntegrationError("Expected the complete pinned callback scope")
    template = read(relative_file(root, callbacks[0]["recipe_template"]))
    if template.get("target") != gate.ACTIVATION_TARGET or template.get("functions") != manifest:
        raise IntegrationError("Callback template differs from reviewed manifest")
    if boundary in STEAM_LEAVES:
        stem, shape = STEAM_LEAVES[boundary]
        proof = gate.REVIEWED_LEAVES[boundary]
        prefix = "config/recipes/steam_27397970_" + stem
        if (callbacks[0]["source"] != proof["inputs"][0] or type(callbacks[0]["body_bytes"]) is not int
                or recipes != {(prefix + ".local.json", prefix + ".example.json")}
                or template.get("inputs") != proof["inputs"] or type(template["functions"][0]["original"]["size"]) is not int
                or digest(canonical(recipe_shape(template))) != shape
                or tuple(file_identity(root, name)["sha256"] for name in proof["inputs"]) != proof["digests"]):
            raise IntegrationError("Changed Steam leaf recipe, source or prefix")
    if boundary in (CHAIN, COLUMN, COLUMN_HELPER, SCORE_COMPLEMENT, SKILL_RANGE, TUNER_MODE):
        # A signed-overflow rewrite can compile to the same instructions.
        # Keep the reviewed arithmetic and translation unit bound at enrollment.
        source, stem, recipe_hash, source_hash = {
            TUNER_MODE: (gate.TUNER_MODE_SOURCE, "tuner_mode",
                         "641acb414f81440b8cd0ee7e61529d73d70b3436c4695fa60c598053c2c642ee",
                         gate.TUNER_MODE_SOURCE_SHA256),
            CHAIN: (gate.CHAIN_SOURCE, "chain_id",
                    "c563e19304c616fc7462c0fece9bc81b1593cf16e62f22f5397f85d09ec748c7",
                    "d361d4ec19f8043485a0783b0d7ac41e46cf1d99595c12f5521add232ca34a13"),
            COLUMN: (gate.COLUMN_SOURCE, "position_column",
                     "d5c598ffa429ac0df27bf9b022baaba7f06464955a881e1b6e4ea5ca5e547199",
                     "6e41da0bcb897c53b58c244567f83763de06d57a6a62a0c4db513a3053b5a149"),
            COLUMN_HELPER: (gate.COLUMN_HELPER_SOURCE, "position_column_helper",
                            "30224eb79ace569cdaaab91ad6e1a73e3a44bf4395818b88b227a950ee058d17",
                            "7fb63f9cdbebd642ea7a566494f61ecffc4e15dc2ed41af119bd27cdc5f20875"),
            SCORE_COMPLEMENT: (gate.SCORE_COMPLEMENT_SOURCE, "score_complement",
                               "6442dbcb9f8d498fc2d52ec0c33a707013a5092fd3b37c5542c0c98f38160960",
                               "48fa794250354f7b0599093ba3b1f7e1e926f190de26d5d26b6f157a965757c7"),
            SKILL_RANGE: (gate.SKILL_RANGE_SOURCE, "skill_range",
                          "7309bb5a4530ebfd7fdef1d22a90ddba7835c6cfdefa72b31876258480733e6d",
                          "5346320a6210a25022070e87f4f07528109ed6cf69a83ed51474bd006af9a87b"),
        }[boundary]
        prefix = "config/recipes/steam_27397970_" + stem
        if (callbacks[0]["source"] != source or type(callbacks[0]["body_bytes"]) is not int
                or recipes != {(prefix + ".local.json", prefix + ".example.json")}
                or template.get("inputs") != [source] or type(template["functions"][0]["original"]["size"]) is not int
                or digest(canonical(recipe_shape(template))) != recipe_hash
                or file_identity(root, source)["sha256"] != source_hash):
            raise IntegrationError("Single callback source or recipe differs from reviewed scope")
    if boundary == OPTION_SEVENTH:
        prefix = "config/recipes/steam_27397970_option_seventh"
        if (any(u["source"] != gate.OPTION_SEVENTH_SOURCE or type(u["body_bytes"]) is not int for u in callbacks)
                or recipes != {(prefix + ".local.json", prefix + ".example.json")}
                or template.get("inputs") != [gate.OPTION_SEVENTH_SOURCE]
                or any(type(f["original"]["size"]) is not int for f in template["functions"])
                or digest(canonical(recipe_shape(template))) !=
                "3ea91237b1281ef2615f2e499370725db3d03c33d471c746f6f246655a6c9d93"
                or file_identity(root, gate.OPTION_SEVENTH_SOURCE)["sha256"] !=
                "5a5b636969174077eb7f9e7780a20b9238609d4270df634829e39fe797139ace"):
            raise IntegrationError("Option source or recipe differs from reviewed scope")
    if boundary == POSITION_SCORE:
        prefix = "config/recipes/steam_27397970_position_score"
        if (any(u["source"] != gate.POSITION_SCORE_SOURCE or type(u["body_bytes"]) is not int for u in callbacks)
                or recipes != {(prefix + ".local.json", prefix + ".example.json")}
                or template.get("inputs") != [gate.POSITION_SCORE_SOURCE]
                or any(type(f["original"]["size"]) is not int for f in template["functions"])
                or digest(canonical(recipe_shape(template))) !=
                "d318735ec35d6ce8175502e50d2f7108295dfbe74702e617db15dda8f3459edb"
                or file_identity(root, gate.POSITION_SCORE_SOURCE)["sha256"] !=
                "56a85b46e596fc4c69a6ae2ca1a9086ad294c0dd4021c1f433d0c06b39ab0319"):
            raise IntegrationError("Position score source or recipe differs from reviewed scope")
    if boundary == TUNER:
        prefix = "config/recipes/steam_27397970_tuner_count"
        if (any(u["source"] != gate.TUNER_SOURCE or type(u["body_bytes"]) is not int for u in callbacks)
                or recipes != {(prefix + ".local.json", prefix + ".example.json")}
                or template.get("inputs") != [gate.TUNER_SOURCE]
                or any(type(f["original"]["size"]) is not int for f in template["functions"])
                or digest(canonical(recipe_shape(template))) !=
                "4988800f38ad923b4b3380a7b89ded86d7310ec043e88c4f9695239c1c6695d0"
                or file_identity(root, gate.TUNER_SOURCE)["sha256"] !=
                "eac50b54397b62a3aa8e0b84e6e78fc115e3cd7717f4c22f455331a208682848"):
            raise IntegrationError("Unexpected tuner source or recipe")
    if boundary == CARD_SEARCH:
        prefix = "config/recipes/steam_27397970_card_search"
        if (any(u["source"] != gate.CARD_SEARCH_SOURCE or type(u["body_bytes"]) is not int for u in callbacks)
                or recipes != {(prefix + ".local.json", prefix + ".example.json")}
                or template.get("inputs") != [gate.CARD_SEARCH_SOURCE]
                or any(type(f["original"]["size"]) is not int for f in template["functions"])
                or digest(canonical(recipe_shape(template))) !=
                "d454543d20f4e2560c782c8f4503b8096105e9d5fbd9b0e3322218c4ff9b4fce"
                or file_identity(root, gate.CARD_SEARCH_SOURCE)["sha256"] !=
                "0494cb35ce7ad4556335c10492ffc0b9628e8a351204456b832e34b6d79e6736"):
            raise IntegrationError("Unexpected card_search source or recipe")
    if boundary == RECURSIVE_FILTER:
        prefix = "config/recipes/steam_27397970_recursive_filter"
        if (any(u["source"] != gate.RECURSIVE_FILTER_SOURCE or type(u["body_bytes"]) is not int for u in callbacks)
                or recipes != {(prefix + ".local.json", prefix + ".example.json")}
                or template.get("inputs") != [gate.RECURSIVE_FILTER_SOURCE]
                or any(type(f["original"]["size"]) is not int for f in template["functions"])
                or digest(canonical(recipe_shape(template))) !=
                "eb0ea4fcf4ac97882ffef677c996fcc23633ee8beb21d0121cc9c20bf84500bb"
                or file_identity(root, gate.RECURSIVE_FILTER_SOURCE)["sha256"] !=
                "f2553f541ff007047267213fe8ae5ca1ba3e02b8ff7d763aae20d3bfe594f2f4"):
            raise IntegrationError("Recursive filter source or recipe differs from reviewed scope")
    if boundary == SIDE_POSITION:
        prefix = "config/recipes/steam_27397970_side_position"
        if (any(u["source"] != gate.SIDE_POSITION_SOURCE or type(u["body_bytes"]) is not int for u in callbacks)
                or recipes != {(prefix + ".local.json", prefix + ".example.json")}
                or template.get("inputs") != gate.SIDE_POSITION_INPUTS
                or any(type(f["original"]["size"]) is not int for f in template["functions"])
                or digest(canonical(recipe_shape(template))) !=
                "de44ba4911562b158a1a470cddb1299511b687658bff69ebbee7ba82f2a1245f"
                or file_identity(root, gate.SIDE_POSITION_INPUTS[1])["sha256"] != gate.SIDE_POSITION_HEADER_SHA256
                or file_identity(root, gate.SIDE_POSITION_SOURCE)["sha256"] !=
                "be800e20b9cbdf2d657341aac9ef5708f0613542c34f64b1ecc74408e8b24443"):
            raise IntegrationError("Side position source or recipe differs from reviewed scope")
    if boundary == OPTION_LINKED:
        prefix = "config/recipes/steam_27397970_option_linked"
        if (any(u["source"] != gate.OPTION_LINKED_SOURCE or type(u["body_bytes"]) is not int for u in callbacks)
                or recipes != {(prefix + ".local.json", prefix + ".example.json")}
                or template.get("inputs") != gate.OPTION_LINKED_INPUTS
                or any(type(f["original"]["size"]) is not int for f in template["functions"])
                or digest(canonical(recipe_shape(template))) !=
                "1e993df7a46c06230400a2ce5b56c14c844a17640d706ac4b180da49ebcb974c"
                or file_identity(root, gate.OPTION_LINKED_INPUTS[1])["sha256"] != gate.OPTION_LINKED_HEADER_SHA256
                or file_identity(root, gate.OPTION_LINKED_SOURCE)["sha256"] !=
                "1051bf08e5e7a258c5aea8e7937600f667d1b85053e2fbb1aabcd835322228b6"):
            raise IntegrationError("Linked option source or recipe differs from reviewed scope")
    if boundary == OPTION_VALUE:
        prefix = "config/recipes/steam_27397970_option_value"
        if (any(u["source"] != gate.OPTION_VALUE_SOURCE or type(u["body_bytes"]) is not int for u in callbacks)
                or recipes != {(prefix + ".local.json", prefix + ".example.json")}
                or template.get("inputs") != gate.OPTION_VALUE_INPUTS
                or any(type(f["original"]["size"]) is not int for f in template["functions"])
                or digest(canonical(recipe_shape(template))) !=
                "1e4331235c6524d2c652759a8da292681abe18edaa6610113c7f70e651c0af95"
                or file_identity(root, gate.OPTION_VALUE_INPUTS[1])["sha256"] != gate.OPTION_VALUE_HEADER_SHA256
                or file_identity(root, gate.OPTION_VALUE_SOURCE)["sha256"] !=
                "6ca5d7cd382b92181fd8c1fae13ff671e9f55dc0a19ad48acfef38e01b957c04"):
            raise IntegrationError("Option value source or recipe differs from reviewed scope")
    if boundary == MASK:
        prefix = "config/recipes/steam_27397970_mask_queries"
        if (any(u["source"] != gate.MASK_SOURCE or type(u["body_bytes"]) is not int for u in callbacks)
                or recipes != {(prefix + ".local.json", prefix + ".example.json")}
                or template.get("inputs") != [gate.MASK_SOURCE]
                or any(type(f["original"]["size"]) is not int for f in template["functions"])
                or digest(canonical(recipe_shape(template))) !=
                "f648e128b0467d35c4bb41b312bf2fe7247390d9a9bdbf152e964a662a66b1db"
                or file_identity(root, gate.MASK_SOURCE)["sha256"] !=
                "f38dd95d1d610376d8cfa63473645890e673a5d4a831284d5e7f0fbde48f73ec"):
            raise IntegrationError("Mask source or recipe differs from reviewed scope")
    if boundary == PROPERTY:
        prefix = "config/recipes/steam_27397970_record_properties"
        if (any(u["source"] != gate.PROPERTY_INPUTS[0] or type(u["body_bytes"]) is not int for u in callbacks)
                or recipes != {(prefix + ".local.json", prefix + ".example.json")}
                or template.get("inputs") != gate.PROPERTY_INPUTS
                or any(type(f["original"]["size"]) is not int for f in template["functions"])
                or digest(canonical(recipe_shape(template))) !=
                "972e545cc6aa7bf7263e9b68c27e3adbe9063d8836808166adc714bd22aedb75"
                or [file_identity(root, name)["sha256"] for name in gate.PROPERTY_INPUTS] !=
                ["ff4dba0f13c08ef6eed76c35298beff3595c14a9a352c572e31bc260e177c70a",
                 "946797ad2a52a9d5aace73e611020a0099122cb41e923ae051876e4b2c5449aa"]):
            raise IntegrationError("Property source, declaration or recipe differs from reviewed scope")
    if boundary == GROUP:
        prefix = "config/recipes/steam_27397970_record_groups"
        if (any(u["source"] != gate.GROUP_INPUTS[0] or type(u["body_bytes"]) is not int for u in callbacks)
                or recipes != {(prefix + ".local.json", prefix + ".example.json")}
                or template.get("inputs") != gate.GROUP_INPUTS
                or any(type(f["original"]["size"]) is not int for f in template["functions"])
                or digest(canonical(recipe_shape(template))) !=
                "2fc3e5f88745a42c7f0afe8b6c6b98e233804333030c3cf5e53b74859150af1c"
                or [file_identity(root, name)["sha256"] for name in gate.GROUP_INPUTS] !=
                ["7289ab0faa06b7975f8c5ac7d19cc19d819eafa705fb5fa418dedc2222fad6a5",
                 "946797ad2a52a9d5aace73e611020a0099122cb41e923ae051876e4b2c5449aa"]):
            raise IntegrationError("Group source, declaration or recipe differs from reviewed scope")
    if boundary == FLAG:
        prefix = "config/recipes/steam_27397970_record_flags"
        if (any(u["source"] != gate.FLAG_INPUTS[0] or type(u["body_bytes"]) is not int for u in callbacks)
                or recipes != {(prefix + ".local.json", prefix + ".example.json")}
                or template.get("inputs") != gate.FLAG_INPUTS
                or any(type(f["original"]["size"]) is not int for f in template["functions"])
                or digest(canonical(recipe_shape(template))) !=
                "17061bda68e7e175b3bec3a09f704dd7f34498dd7bdaa0a443e58950cbbedf5d"
                or [file_identity(root, name)["sha256"] for name in gate.FLAG_INPUTS] !=
                ["4cc0037815d57b8c710b9ea1dcde78dd189542d54e90f94f64a1982fb5cdf238",
                 "946797ad2a52a9d5aace73e611020a0099122cb41e923ae051876e4b2c5449aa"]):
            raise IntegrationError("Flag source, declaration or recipe differs from reviewed scope")
    if boundary == FLAG_INDEX:
        prefix = "config/recipes/steam_27397970_record_flag_index"
        if (any(u["source"] != gate.FLAG_INDEX_INPUTS[0] or type(u["body_bytes"]) is not int for u in callbacks)
                or recipes != {(prefix + ".local.json", prefix + ".example.json")}
                or template.get("inputs") != gate.FLAG_INDEX_INPUTS
                or any(type(f["original"]["size"]) is not int for f in template["functions"])
                or digest(canonical(recipe_shape(template))) !=
                "ccb7ce1e146a34e86479977ac42962e312d3c5bc45ee255c144530b1b40f0229"
                or [file_identity(root, name)["sha256"] for name in gate.FLAG_INDEX_INPUTS] !=
                ["c37c5605e40ffc29b5b5d1ee154f344eaa084e8b47c2b11bf2892845dd81c363",
                 "946797ad2a52a9d5aace73e611020a0099122cb41e923ae051876e4b2c5449aa",
                 "65342c115509b741c1d7fe79186bf5fd5c1210056a115174ec466c01412ed610"]):
            raise IntegrationError("Indexed flag source, declaration or recipe differs from reviewed scope")
    if boundary == FIELD_ID:
        prefix = "config/recipes/steam_27397970_field_ids"
        if (any(u["source"] != gate.FIELD_ID_SOURCE or type(u["body_bytes"]) is not int for u in callbacks)
                or recipes != {(prefix + ".local.json", prefix + ".example.json")}
                or template.get("inputs") != [gate.FIELD_ID_SOURCE]
                or any(type(f["original"]["size"]) is not int for f in template["functions"])
                or digest(canonical(recipe_shape(template))) !=
                "9b5af850456219fa126c15250cc2cb25bc5a17d8c8760a9c0a77a0a920fb951c"
                or file_identity(root, gate.FIELD_ID_SOURCE)["sha256"] !=
                "bd204e7c4e6a3577e74bb31fe47814be6c3fc132889dd5119dbedbdbe13256da"):
            raise IntegrationError("Field ID source or recipe differs from reviewed scope")
    if boundary == SELECTION_KEY:
        if (any(u["source"] != gate.SELECTION_KEY_SOURCE for u in callbacks)
                or recipes != {("config/recipes/steam_27397970_selection_keys.local.json",
                                "config/recipes/steam_27397970_selection_keys.example.json")}
                or template.get("inputs") != gate.SELECTION_KEY_INPUTS
                or any(type(f["original"]["size"]) is not int for f in template["functions"])
                or digest(canonical(recipe_shape(template))) !=
                "7ebfa5bc6b51b82745e70630c3dca900ff198f3d7a001ecbe6a42aa7105b1189"
                or file_identity(root, gate.SELECTION_KEY_INPUTS[1])["sha256"] != gate.SELECTION_KEY_HEADER_SHA256):
            raise IntegrationError("Selection key recipe, source or descriptor differs from reviewed scope")
    if boundary == CONTEXT:
        if (any(u["source"] != gate.CONTEXT_SOURCE for u in callbacks)
                or recipes != {("config/recipes/steam_27397970_contexts.local.json",
                                "config/recipes/steam_27397970_contexts.example.json")}
                or template.get("inputs") != gate.CONTEXT_INPUTS
                or any(type(f["original"]["size"]) is not int for f in template["functions"])
                or digest(canonical(recipe_shape(template))) !=
                "2de03ed2dfcc51500284c799056f93ff7fd1d805259bb58aaee770ae17e95970"
                or file_identity(root, gate.CONTEXT_INPUTS[1])["sha256"] != gate.CONTEXT_HEADER_SHA256):
            raise IntegrationError("Context recipe, source or shared descriptor differs from reviewed scope")
    if boundary == SELECTION:
        if (any(u["source"] != gate.SELECTION_SOURCE for u in callbacks)
                or template.get("inputs") != gate.SELECTION_INPUTS
                or any(type(f["original"]["size"]) is not int for f in template["functions"])):
            raise IntegrationError("Selection template or source differs from reviewed manifest")
    if boundary == REGISTRY:
        if (any(u["source"] != gate.REGISTRY_SOURCE for u in callbacks)
                or template.get("inputs") != gate.REGISTRY_INPUTS
                or any(type(f["original"]["size"]) is not int for f in template["functions"])):
            raise IntegrationError("Registry template or source differs from reviewed manifest")
    if boundary == POSITION:
        if (any(u["source"] != gate.POSITION_SOURCE for u in callbacks)
                or template.get("inputs") != [gate.POSITION_SOURCE]
                or any(type(f["original"]["size"]) is not int for f in template["functions"])):
            raise IntegrationError("Position template or source differs from reviewed manifest")


def load_scope(root, scope=None):
    scope = read(root / "config/scope.json") if scope is None else scope
    if set(scope) != {"schema_version", "name", "inventory_complete", "engine_total_units", "engine_total_body_bytes", "units"}:
        raise IntegrationError("Unexpected enrolled-scope fields")
    if (scope["schema_version"] != 1 or scope["inventory_complete"] is not False
            or scope["engine_total_units"] is not None or scope["engine_total_body_bytes"] is not None):
        raise IntegrationError("Whole-engine inventory is not established")
    if not isinstance(scope["name"], str) or not scope["units"]:
        raise IntegrationError("The accepted enrolled scope must not be empty")
    targets = read(root / "config/targets.json")["targets"]
    seen = set()
    for unit in scope["units"]:
        if set(unit) != UNIT_FIELDS or unit["id"] in seen or not IDENTIFIER.fullmatch(unit["id"]):
            raise IntegrationError("Invalid or duplicate enrolled unit")
        seen.add(unit["id"])
        if unit["target"] not in targets or not re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*", unit["name"]):
            raise IntegrationError("Unknown target or invalid function name")
        if not re.fullmatch(r"0x[0-9a-f]+", unit["original_rva"]) or unit["boundary"] not in {LEAF, ACTIVATION, POSITION, REGISTRY, SELECTION, CONTEXT, SELECTION_KEY, CHAIN, COLUMN, COLUMN_HELPER, SCORE_COMPLEMENT, TUNER, TUNER_MODE, CARD_SEARCH, RECURSIVE_FILTER, SIDE_POSITION, OPTION_LINKED, OPTION_VALUE, MASK, PROPERTY, GROUP, FLAG, FLAG_INDEX, FIELD_ID, SKILL_RANGE, OPTION_SEVENTH, POSITION_SCORE, *STEAM_LEAVES}:
            raise IntegrationError("Only reviewed strict boundaries can be enrolled")
        positive(unit["body_bytes"]); checked_hash(unit["body_sha256"])
        if source_name(root, unit["source"]) != unit["source"]:
            raise IntegrationError("Invalid enrolled source")
        for key in ("recipe", "recipe_template"):
            relative_file(root, unit[key])
            if not unit[key].startswith("config/recipes/") or not unit[key].endswith(".json"):
                raise IntegrationError("Recipe must live under config/recipes")
        if unit["recipe_template"].endswith(".local.json"):
            raise IntegrationError("Public recipe template cannot be machine-local")
        first_day = date.fromisoformat(unit["first_recorded_date"])
        evidence = unit["acceptance_evidence"]
        if unit["date_basis"] == "published-progress-snapshot-date":
            if set(evidence) != {"receipt_sha256", "publication_snapshot_sha256"}:
                raise IntegrationError("Historical publication needs its frozen evidence basis")
            for value in evidence.values():
                checked_hash(value)
        elif unit["date_basis"] == "verified-local-enrollment-date":
            if set(evidence) != {"receipt_sha256", "recorded_at"}:
                raise IntegrationError("New enrollment needs its verified receipt and UTC time")
            checked_hash(evidence["receipt_sha256"])
            stamp = evidence["recorded_at"]
            if not isinstance(stamp, str) or not stamp.endswith("Z"):
                raise IntegrationError("Enrollment time must be explicit UTC")
            recorded = datetime.fromisoformat(stamp.replace("Z", "+00:00"))
            if recorded.date() != first_day or recorded > datetime.now(timezone.utc):
                raise IntegrationError("Enrollment date differs from its recorded UTC time")
        else:
            raise IntegrationError("First recorded day needs its frozen evidence basis")
        for key in ("contributor", "model"):
            if unit[key] is not None and (not isinstance(unit[key], str) or not re.fullmatch(r"[A-Za-z0-9_. +@-]{1,100}", unit[key])):
                raise IntegrationError("Invalid recorded attribution")
    validate_callbacks(root, scope["units"], targets)
    check_ranges(scope["units"])
    return scope


def prevent_regression(scope, previous):
    """Once accepted, an identity/range/date cannot disappear or be shortened."""
    if not previous:
        return
    current = {unit["id"]: unit for unit in scope["units"]}
    immutable = {"id", "target", "name", "original_rva", "body_bytes", "body_sha256", "boundary",
                 "first_recorded_date", "date_basis", "acceptance_evidence", "contributor", "model"}
    for old in previous["units"]:
        if old["id"] not in current:
            raise IntegrationError("An accepted unit disappeared from the enrolled scope")
        if any(old[key] != current[old["id"]][key] for key in immutable):
            raise IntegrationError("An accepted unit changed identity, shrank, or rewrote its acceptance history")


def committed_snapshots(root):
    """Check available acceptance history; Git failures must not erase the baseline.

    Public CI checks HEAD and its fetched parent. This detects an ordinary commit
    dropping acceptance, but cannot authenticate deliberately rewritten history.
    """
    def git(*args):
        return subprocess.run(["git", *args], cwd=root, capture_output=True, text=True, timeout=10)

    repository = git("rev-parse", "--is-inside-work-tree")
    if repository.returncode:
        if "not a git repository" in repository.stderr.lower():
            return  # Standalone fixture/exported checkout, explicitly no history.
        raise IntegrationError("Cannot inspect committed acceptance: " + repository.stderr.strip())
    for ref in ("HEAD", "HEAD^"):
        resolved = git("rev-parse", "--verify", "--quiet", ref)
        if resolved.returncode == 1:
            continue  # Unborn or genuinely unavailable parent, including bootstrap.
        if resolved.returncode:
            raise IntegrationError("Cannot resolve acceptance baseline: " + resolved.stderr.strip())
        listed = git("ls-tree", ref, "--", "config/integration.json")
        if listed.returncode:
            raise IntegrationError("Cannot inspect acceptance tree: " + listed.stderr.strip())
        if not listed.stdout.strip():
            continue  # Initial commit predates the integration ledger.
        result = git("show", f"{ref}:config/integration.json")
        if result.returncode:
            raise IntegrationError("Cannot read committed acceptance: " + result.stderr.strip())
        yield json.loads(result.stdout)


def prior_snapshots(root):
    path = root / "config/integration.json"
    if path.is_file():
        yield read(path)
    yield from committed_snapshots(root)


def load_gate(root):
    spec = importlib.util.spec_from_file_location("enrolled_matching_gate", root / BINDINGS["matcher"])
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def validate_snapshot(root, data):
    """Public checkout consistency only; never claim that CI reran native matching."""
    expected = {"schema_version", "id", "status", "completed_at", "verification", "bindings", "units", "previous_integration_sha256", "payload_sha256"}
    if set(data) != expected or data["schema_version"] != 1 or data["status"] != "passed":
        raise IntegrationError("A successful integration snapshot is required")
    if not re.fullmatch(r"\d{8}T\d{6}Z-[0-9a-f]{32}", data["id"]):
        raise IntegrationError("Invalid integration ID")
    if not isinstance(data["completed_at"], str) or not data["completed_at"].endswith("Z"):
        raise IntegrationError("Integration time must be explicit UTC")
    completed = datetime.fromisoformat(data["completed_at"].replace("Z", "+00:00"))
    if data["verification"] != "local-native-full-enrolled-scope":
        raise IntegrationError("Unexpected integration verification claim")
    if data["payload_sha256"] != digest(canonical({k: v for k, v in data.items() if k != "payload_sha256"})):
        raise IntegrationError("Integration payload digest mismatch")
    if data["previous_integration_sha256"] is not None:
        checked_hash(data["previous_integration_sha256"])
    if set(data["bindings"]) != set(BINDINGS):
        raise IntegrationError("Integration bindings are incomplete")
    for key, value in BINDINGS.items():
        if data["bindings"][key] != file_identity(root, value):
            raise IntegrationError(f"Stale integration binding: {key}")
    scope = load_scope(root)
    for previous in committed_snapshots(root):
        prevent_regression(scope, previous)
    units = {u["id"]: u for u in scope["units"]}
    if len(data["units"]) != len(units) or {u["id"] for u in data["units"]} != set(units):
        raise IntegrationError("Integration does not cover every enrolled unit")
    targets = read(root / "config/targets.json")["targets"]
    for unit in data["units"]:
        enrolled = units[unit["id"]]
        if set(unit) != PUBLIC_UNIT_FIELDS or unit["status"] != "integrated":
            raise IntegrationError("Unexpected integrated-unit fields")
        for key in UNIT_FIELDS - {"recipe", "recipe_template"}:
            if unit[key] != enrolled[key]:
                raise IntegrationError("Integrated unit differs from enrolled acceptance")
        if date.fromisoformat(unit["first_recorded_date"]) > completed.date():
            raise IntegrationError("Acceptance date is after integration")
        if (unit["date_basis"] == "verified-local-enrollment-date"
                and datetime.fromisoformat(unit["acceptance_evidence"]["recorded_at"].replace("Z", "+00:00")) > completed):
            raise IntegrationError("Enrollment timestamp is after integration completion")
        if unit["target_sha256"] != targets[unit["target"]]["sha256"]:
            raise IntegrationError("Integrated target identity differs")
        if unit["recipe_id"] != digest(enrolled["recipe"].encode()):
            raise IntegrationError("Recipe identifier differs")
        for key in ("receipt_sha256", "dependency_manifest_sha256"):
            checked_hash(unit[key])
        template = read(relative_file(root, enrolled["recipe_template"]))
        specifications = [f for f in template["functions"] if f["name"] == unit["name"]]
        if len(specifications) != 1 or template["target"] != unit["target"]:
            raise IntegrationError("Public recipe does not identify the enrolled function")
        original_spec = specifications[0]["original"]
        if (original_spec.get("boundary") != unit["boundary"] or original_spec.get("size") != unit["body_bytes"]
                or ("rva" in original_spec and int(original_spec["rva"], 0) != int(unit["original_rva"], 16))):
            raise IntegrationError("Public recipe range differs from enrolled acceptance")
        binding = unit["recipe_binding"]
        if set(binding) != {"template", "shape_sha256", "local_sha256"} or binding["template"] != file_identity(root, enrolled["recipe_template"]):
            raise IntegrationError("Recipe template changed")
        if binding["shape_sha256"] != digest(canonical(recipe_shape(template))):
            raise IntegrationError("Recipe shape differs from its public template")
        checked_hash(binding["local_sha256"])
        expected_inputs = [file_identity(root, source_name(root, name)) for name in template["inputs"]]
        if unit["inputs"] != expected_inputs or unit["source"] not in [x["path"] for x in expected_inputs]:
            raise IntegrationError("Source/dependency input changed")
        tools = [{"name": name, "sha256": value["sha256"]} for name, value in sorted(template["tools"].items())]
        components = recipe_shape(template)["toolchainFiles"]
        for values, expected_values in ((unit["tools"], tools), (unit["toolchain_files"], components)):
            if [{k: v for k, v in item.items() if k != "bytes"} for item in values] != expected_values:
                raise IntegrationError("Compiler dependency pins differ from the template")
            for item in values:
                if set(item) != {"name", "sha256", "bytes"}:
                    raise IntegrationError("Private/unexpected compiler identity fields")
                positive(item["bytes"]); checked_hash(item["sha256"])
    check_ranges(data["units"])
    return data


def verify_receipt(root, report, recipe_path, recipe, enrolled, bindings, targets):
    boundaries = {unit["boundary"] for unit in enrolled}
    if boundaries not in ({LEAF}, {ACTIVATION}, {POSITION}, {REGISTRY}, {SELECTION}, {CONTEXT}, {SELECTION_KEY},
                          {CHAIN}, {COLUMN}, {COLUMN_HELPER}, {SCORE_COMPLEMENT}, {TUNER}, {TUNER_MODE}, {CARD_SEARCH}, {RECURSIVE_FILTER}, {SIDE_POSITION}, {OPTION_LINKED}, {OPTION_VALUE}, {MASK}, {PROPERTY}, {GROUP}, {FLAG}, {FLAG_INDEX}, {FIELD_ID}, {SKILL_RANGE}, {OPTION_SEVENTH}, {POSITION_SCORE}, *({k} for k in STEAM_LEAVES)):
        raise IntegrationError("A recipe must use one reviewed boundary")
    boundary, = boundaries
    callbacks = boundary != LEAF
    policy = boundary if callbacks else "leaf-return-u32-v2"
    anchors = STANDARD_ANCHORS
    if callbacks:
        validate_callbacks(root, enrolled, targets)
        gate = load_gate(root)
        anchors = {POSITION: {"pe-position-table"}, ACTIVATION: {"pe-activation-pair"},
                   REGISTRY: {"pe-registry-condition"}, SELECTION: {"pe-selection-condition"},
                   CONTEXT: {"pe-activation-context"}, SELECTION_KEY: {"pe-selection-key"},
                   CHAIN: {"pe-chain-id"}, COLUMN: {"pe-position-column"},
                   COLUMN_HELPER: {"pe-position-column-helper"},
                   SCORE_COMPLEMENT: {"pe-score-complement"},
                   TUNER: {"pe-fusion-export-tail"},
                   TUNER_MODE: {"pe-tuner-mode-direct"},
                   **{k: {v["anchor"]} for k, v in gate.REVIEWED_LEAVES.items()},
                   CARD_SEARCH: {"pe-card-search"},
                   RECURSIVE_FILTER: {"pe-recursive-filter"},
                   SIDE_POSITION: {"pe-side-position"},
                   OPTION_LINKED: {"pe-option-linked"},
                   OPTION_VALUE: {"pe-option-value"},
                   MASK: {"pe-mask-calls"},
                   PROPERTY: {"pe-property-calls"},
                   GROUP: {"pe-group-callers"},
                   FLAG: {"pe-flag-callers"},
                   FLAG_INDEX: {"pe-flag-index-callers"},
                   FIELD_ID: {"pe-field-id"}, SKILL_RANGE: {"pe-skill-range"},
                   OPTION_SEVENTH: {"pe-option-seventh"},
                   POSITION_SCORE: {"pe-position-score"}}[boundary]
        try:
            actual_policy = gate.recipe_policy(recipe)
        except gate.GateError as exc:
            raise IntegrationError("Callback recipe differs from the reviewed policy") from exc
        if actual_policy != policy or len(report.get("compilerObjects", [])) != 1:
            raise IntegrationError("Expected a single callback object and the complete reviewed recipe")
    if report.get("status") != "matched" or report.get("acceptancePolicy") != policy:
        raise IntegrationError("Fresh strict matching failed or used an obsolete acceptance policy")
    if (report.get("buildProfile") != "msvc-x64-closed-v1" or report.get("declaredInputsClosed") is not True
            or not isinstance(report.get("dependencies"), list) or not report["dependencies"]):
        raise IntegrationError("Closed compiler dependency evidence is required")
    if report.get("matchingGate", {}).get("sha256") != bindings["matcher"]["sha256"]:
        raise IntegrationError("Receipt used a stale matcher")
    if report.get("recipe", {}).get("sha256") != digest(recipe_path.read_bytes()) or Path(report["recipe"]["path"]).resolve() != recipe_path.resolve():
        raise IntegrationError("Receipt is not bound to the freshly run recipe")
    target = targets[recipe["target"]]
    if report.get("targetName") != recipe["target"] or any(report["target"][key] != target[key] for key in ("sha256", "bytes")):
        raise IntegrationError("Receipt target mismatch")
    inputs = [file_identity(root, source_name(root, name)) for name in recipe["inputs"]]
    actual = [{"path": source_name(root, item["path"]), "sha256": item["sha256"], "bytes": item["bytes"]} for item in report["inputs"]]
    if actual != inputs:
        raise IntegrationError("Receipt source/dependency identities differ")
    source_policy = report.get("sourcePolicy", {})
    if (source_policy.get("policy") != "readable-cpp-heuristic-v1" or source_policy.get("status") != "passed"
            or source_policy.get("inputCount") != len(inputs)):
        raise IntegrationError("Readable source policy evidence is missing")
    declared = {item["path"] for item in inputs}
    sources = {name for name in declared if PurePosixPath(name).suffix in {".c", ".cc", ".cpp", ".cxx"}}
    compiled, observed = [], set()
    for dependency in report["dependencies"]:
        source = source_name(root, dependency["source"])
        seen = {source_name(root, name) for name in dependency["observedInputs"]}
        if dependency.get("version") != "1.2" or source not in sources or source not in seen:
            raise IntegrationError("Invalid compiler-produced source dependency record")
        record = dependency["record"]
        raw = Path(record["path"]).read_bytes()
        if digest(raw) != record["sha256"] or len(raw) != record["bytes"]:
            raise IntegrationError("Compiler dependency record changed")
        compiled.append(source)
        observed.update(seen)
    if set(compiled) != sources or len(compiled) != len(sources) or observed != declared:
        raise IntegrationError("Compiler-observed inputs do not close the declared source/header set")
    tool_policy = report.get("toolDependencies", {})
    if (tool_policy.get("policy") != "msvc-static-delay-and-known-backends-v1"
            or tool_policy.get("localFileCount") != len(report["tools"]) + len(report.get("toolchainFiles", []))):
        raise IntegrationError("Compiler tool dependency closure is missing")
    if not report.get("compilerObjects"):
        raise IntegrationError("Compiler-produced object evidence is required")
    for item in report["compilerObjects"]:
        object_bytes = Path(item["path"]).read_bytes()
        if digest(object_bytes) != item["sha256"] or len(object_bytes) != item["bytes"]:
            raise IntegrationError("Compiler-produced object changed")
    if boundary in (POSITION, REGISTRY, SELECTION, CONTEXT, SELECTION_KEY, CHAIN, COLUMN, COLUMN_HELPER, SCORE_COMPLEMENT, TUNER, TUNER_MODE, CARD_SEARCH, RECURSIVE_FILTER, SIDE_POSITION, OPTION_LINKED, OPTION_VALUE, MASK, PROPERTY, GROUP, FLAG, FLAG_INDEX, FIELD_ID, SKILL_RANGE, OPTION_SEVENTH, POSITION_SCORE, *STEAM_LEAVES):
        # Bind the enrollment and integration receipt to the exact linked output
        # and rederive every claimed row from the retained artifacts.
        linked = report.get("rebuilt", {})
        if not linked.get("path"):
            raise IntegrationError("Missing linked callback output")
        image = Path(linked["path"]).read_bytes()
        if digest(image) != linked.get("sha256") or len(image) != linked.get("bytes"):
            raise IntegrationError("Linked callback output changed")
        try:
            read_originals, compare = {
                POSITION: (gate.position_originals, gate.compare_positions),
                REGISTRY: (gate.registry_originals, gate.compare_registry),
                SELECTION: (gate.selection_originals, gate.compare_selection),
                CONTEXT: (gate.context_originals, gate.compare_contexts),
                SELECTION_KEY: (gate.selection_key_originals, gate.compare_selection_keys),
                CHAIN: (gate.chain_originals, gate.compare_chain),
                COLUMN: (gate.column_originals, gate.compare_column),
                COLUMN_HELPER: (gate.column_helper_originals, gate.compare_column_helper),
                SCORE_COMPLEMENT: (gate.score_complement_originals, gate.compare_score_complement),
                TUNER: (gate.tuner_originals, gate.compare_tuner),
                TUNER_MODE: (gate.tuner_mode_originals, gate.compare_tuner_mode),
                **{k: gate.reviewed_leaf_readers(k) for k in STEAM_LEAVES},
                CARD_SEARCH: (gate.card_search_originals, gate.compare_card_search),
                RECURSIVE_FILTER: (gate.recursive_filter_originals, gate.compare_recursive_filters),
                SIDE_POSITION: (gate.side_position_originals, gate.compare_side_positions),
                OPTION_LINKED: (gate.option_linked_originals, gate.compare_linked_options),
                OPTION_VALUE: (gate.option_value_originals, gate.compare_option_values),
                MASK: (gate.mask_originals, gate.compare_masks),
                PROPERTY: (gate.property_originals, gate.compare_properties),
                GROUP: (gate.group_originals, gate.compare_groups),
                FLAG: (gate.flag_originals, gate.compare_flags),
                FLAG_INDEX: (gate.flag_index_originals, gate.compare_flag_index),
                FIELD_ID: (gate.field_id_originals, gate.compare_field_ids),
                SKILL_RANGE: (gate.skill_range_originals, gate.compare_skill_range),
                OPTION_SEVENTH: (gate.option_seventh_originals, gate.compare_option_seventh),
                POSITION_SCORE: (gate.position_score_originals, gate.compare_position_score),
            }[boundary]
            originals = read_originals(gate.Image(Path(report["target"]["path"]).read_bytes()))
            rows = compare(originals, gate.Image(image), object_bytes)
        except gate.GateError as exc:
            raise IntegrationError("Callback artifact verification failed") from exc
        if report["functions"] != rows:
            raise IntegrationError("Callback receipt differs from retained artifacts")
    functions = {item["name"]: item for item in report["functions"]}
    if len(functions) != len(report["functions"]) or set(functions) != {u["name"] for u in enrolled}:
        raise IntegrationError("Fresh recipe omitted or duplicated an enrolled function")
    for unit in enrolled:
        item = functions[unit["name"]]
        original, rebuilt = item["original"], item["rebuilt"]
        if (item["status"] != "matched" or item.get("firstDifferentByte") is not None
                or original["rva"].lower() != unit["original_rva"] or original["size"] != unit["body_bytes"]
                or original["sha256"] != unit["body_sha256"] or original["boundary"] != unit["boundary"]
                or rebuilt.get("boundary") != unit["boundary"]
                or original.get("entryAnchor") not in anchors
                or rebuilt.get("entryAnchor") not in ({"pe-export"} if callbacks else STANDARD_ANCHORS)
                or len(bytes.fromhex(original["hex"])) != unit["body_bytes"]
                or original["size"] != rebuilt["size"] or original["sha256"] != rebuilt["sha256"]
                or digest(bytes.fromhex(original["hex"])) != original["sha256"] or original["hex"] != rebuilt["hex"]):
            raise IntegrationError("Fresh native result changed, shrank or failed its accepted body")
    return inputs


def run_integration(root=ROOT, targets_override=None):
    root = root.resolve()
    attempt = datetime.now(timezone.utc).strftime("%Y%m%dT%H%M%SZ-") + uuid.uuid4().hex
    state_path = root / "Results/Integration/state.json"
    write(state_path, {"id": attempt, "status": "running"})
    try:
        scope = load_scope(root)
        previous = list(prior_snapshots(root))
        for old in previous:
            prevent_regression(scope, old)
        targets = read(root / "config/targets.json")["targets"]
        if targets_override:
            overrides = read(targets_override)["targets"]
            if ({name: {k: v for k, v in value.items() if k != "path"} for name, value in overrides.items()}
                    != {name: {k: v for k, v in value.items() if k != "path"} for name, value in targets.items()}):
                raise IntegrationError("--targets may relocate inputs but cannot change pinned identities")
            targets = overrides
        bindings = {key: file_identity(root, value) for key, value in BINDINGS.items()}
        verify_new_enrollments(root, scope, previous, bindings, targets)
        gate = load_gate(root)
        grouped = {}
        for unit in scope["units"]:
            grouped.setdefault(unit["recipe"], []).append(unit)
        directory = root / "Results/Integration" / attempt
        directory.mkdir(parents=True, exist_ok=False)
        public_units = []
        failures = []
        for relative, enrolled in sorted(grouped.items()):
            recipe_path = relative_file(root, relative)
            recipe = read(recipe_path)
            templates = {u["recipe_template"] for u in enrolled}
            if len(templates) != 1:
                raise IntegrationError("One local recipe has conflicting public templates")
            template_path = next(iter(templates))
            template = read(relative_file(root, template_path))
            if recipe_shape(recipe) != recipe_shape(template):
                raise IntegrationError("Local recipe differs from public template beyond machine paths")
            if recipe["target"] != enrolled[0]["target"] or any(u["target"] != recipe["target"] for u in enrolled):
                raise IntegrationError("Recipe target differs from enrolled units")
            if len(recipe["functions"]) != len(enrolled) or {f["name"] for f in recipe["functions"]} != {u["name"] for u in enrolled}:
                raise IntegrationError("Every recipe function must be explicitly enrolled")
            recipe_id = digest(relative.encode())
            receipt_path = directory / (recipe_id + ".json")
            try:
                report = gate.run_recipe(recipe_path, targets)  # Always compiles afresh; no receipt reuse.
                write(receipt_path, report)
                inputs = verify_receipt(root, report, recipe_path, recipe, enrolled, bindings, targets)
            except Exception as error:
                failures.append({"recipe_id": recipe_id, "error": str(error)})
                if not receipt_path.is_file():
                    write(receipt_path, {"status": "failed", "error": str(error)})
                continue
            for unit in enrolled:
                public_units.append({**{k: v for k, v in unit.items() if k not in {"recipe", "recipe_template"}},
                    "status": "integrated", "target_sha256": targets[unit["target"]]["sha256"], "recipe_id": recipe_id,
                    "inputs": inputs, "recipe_binding": {"template": file_identity(root, template_path),
                    "shape_sha256": digest(canonical(recipe_shape(recipe))), "local_sha256": digest(recipe_path.read_bytes())},
                    "tools": [{"name": name, "sha256": item["sha256"], "bytes": item["bytes"]} for name, item in sorted(report["tools"].items())],
                    "toolchain_files": [{"name": str(item["path"]).replace("\\", "/").rsplit("/", 1)[-1],
                                         "sha256": item["sha256"], "bytes": item["bytes"]} for item in report.get("toolchainFiles", [])],
                    "dependency_manifest_sha256": digest(canonical(report["dependencies"])), "receipt_sha256": digest(receipt_path.read_bytes())})
        if failures:
            write(directory / "failures.json", failures)
            raise IntegrationError(f"Full enrolled integration failed for {len(failures)} recipe(s); no success ledger published")
        data = {"schema_version": 1, "id": attempt, "status": "passed", "completed_at": datetime.now(timezone.utc).isoformat().replace("+00:00", "Z"),
                "verification": "local-native-full-enrolled-scope", "bindings": bindings,
                "units": sorted(public_units, key=lambda u: u["id"]),
                "previous_integration_sha256": digest(canonical(previous[0])) if previous else None}
        data["payload_sha256"] = digest(canonical(data))
        validate_snapshot(root, data)  # Rechecks every source/producer after the last build.
        write(root / "config/integration.json", data)
        write(state_path, {"id": attempt, "status": "passed", "snapshot_sha256": digest(canonical(data))})
        return data
    except Exception as error:
        write(state_path, {"id": attempt, "status": "failed", "error": str(error)})
        raise


def verify_new_enrollments(root, scope, previous, bindings, targets):
    """New acceptance dates come from a fresh local enrollment, never a guessed publication.

    Later rebuilds keep that first record unchanged. As elsewhere, this is local
    maintainer evidence, not an authenticated external clock or signed attestation.
    """
    accepted = {unit["id"] for snapshot in previous for unit in snapshot["units"]}
    fresh = [unit for unit in scope["units"] if unit["id"] not in accepted]
    grouped = {}
    for unit in fresh:
        if unit["date_basis"] != "verified-local-enrollment-date":
            if accepted:
                raise IntegrationError("New units require a verified local enrollment, not a historical publication date")
            # Initial historical migration only; later additions use fresh evidence.
            continue
        grouped.setdefault(unit["acceptance_evidence"]["receipt_sha256"], []).append(unit)
    for receipt_hash, enrolled in grouped.items():
        path = root / "Results/Enrollment" / (receipt_hash + ".json")
        if digest(path.read_bytes()) != receipt_hash:
            raise IntegrationError("First enrollment receipt changed")
        record = read(path)
        if (set(record) != {"schema_version", "recorded_at", "unit_ids", "matching_receipt"}
                or record["schema_version"] != 1
                or sorted(record["unit_ids"]) != sorted(u["id"] for u in enrolled)
                or any(record["recorded_at"] != u["acceptance_evidence"]["recorded_at"] for u in enrolled)):
            raise IntegrationError("First enrollment record differs from the declared acceptance")
        recipes = {u["recipe"] for u in enrolled}
        if len(recipes) != 1:
            raise IntegrationError("First enrollment receipt spans different recipes")
        recipe_path = relative_file(root, next(iter(recipes)))
        verify_receipt(root, record["matching_receipt"], recipe_path, read(recipe_path), enrolled, bindings, targets)


def current_local_receipts(root=ROOT):
    """Return (Path, full receipt) pairs from the latest successful full integration only."""
    root = root.resolve()
    data = validate_snapshot(root, read(root / "config/integration.json"))
    state = read(root / "Results/Integration/state.json")
    if state != {"id": data["id"], "status": "passed", "snapshot_sha256": digest(canonical(data))}:
        raise IntegrationError("Latest local integration did not pass; historical success cannot be published")
    reports = {}
    scope = {u["id"]: u for u in load_scope(root)["units"]}
    targets = read(root / "config/targets.json")["targets"]
    for unit in data["units"]:
        path = root / "Results/Integration" / data["id"] / (unit["recipe_id"] + ".json")
        if digest(path.read_bytes()) != unit["receipt_sha256"]:
            raise IntegrationError("Private integration receipt changed")
        report = read(path)
        target_data = Path(report["target"]["path"]).read_bytes()
        if digest(target_data) != report["target"]["sha256"] or len(target_data) != report["target"]["bytes"]:
            raise IntegrationError("Native target changed since integration")
        enrolled = [scope[u["id"]] for u in data["units"] if u["recipe_id"] == unit["recipe_id"]]
        recipe_path = relative_file(root, scope[unit["id"]]["recipe"])
        recipe = read(recipe_path)
        verify_receipt(root, report, recipe_path, recipe, enrolled, data["bindings"], targets)
        if digest(canonical(report["dependencies"])) != unit["dependency_manifest_sha256"]:
            raise IntegrationError("Compiler dependency manifest changed")
        for item in list(report["tools"].values()) + report.get("toolchainFiles", []):
            raw = Path(item["path"]).read_bytes()
            if digest(raw) != item["sha256"] or len(raw) != item["bytes"]:
                raise IntegrationError("Compiler dependency changed since integration")
        reports[path] = report
    return sorted(reports.items(), key=lambda item: str(item[0]))


def validate_local_state(root, data):
    if read(root / "config/integration.json") != data:
        raise IntegrationError("Requested snapshot is not the current local integration")
    current_local_receipts(root)
    return data


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--check", action="store_true", help="Public checkout consistency only; does not rerun native matching")
    parser.add_argument("--targets", type=Path, help="Private target path overrides with identical pins")
    args = parser.parse_args(argv)
    if args.check:
        validate_snapshot(ROOT, read(ROOT / "config/integration.json"))
        print("Integration snapshot consistent; native binaries/compiler were NOT independently verified.")
    else:
        result = run_integration(ROOT, args.targets)
        print(f"Full enrolled integration passed: {len(result['units'])} units, {sum(u['body_bytes'] for u in result['units'])} bytes.")
    return 0


if __name__ == "__main__":
    try:
        raise SystemExit(main())
    except (OSError, ValueError, KeyError) as error:
        print(f"Integration failed: {error}", file=sys.stderr)
        raise SystemExit(2)
