"""Write the old file formats the content editors (ATools: WorldEditor, GUIEditor, ModelEditor) read, from today's data.

usage: py -3 -I scripts/data/export-legacy.py [--out DIR] [--language English] [--encoding utf-16|cp949]

ATools (upstream copy in Source/ToolSource/ATools) still reads the pre-CSV formats: Masquerade.prj, the model and terrain
scripts, propMover/propItem as positional tab separated rows, character scripts, a 'IDS_ text' string file, and for the
GUIEditor resData.inc/resData.txt.txt/resData.h. This script writes all of them into one folder (default Output/atools,
git-ignored), together with copies of the define headers, so the folder is a complete ATools working set. What is
written, what is approximate and how to use it is in the README.txt it writes. Proof: scripts/data/export-legacy-check.py.

Encodings: ATools reads a file that starts with the UTF-16LE BOM as UTF-16 and any other file in the system ANSI code page
(QString::fromLocal8Bit). The default writes the text files (scripts, strings) as UTF-16LE with BOM, the encoding of the
original .inc/.txt.txt files and of what the GUIEditor saves, so they read the same on any Windows locale; the tables
that hold only ASCII (prj, propMover, propItem) are written as plain ASCII. --encoding cp949 writes every file as CP949
instead (reads right only on a Korean locale) and reports the characters CP949 cannot hold. Lines end with CRLF (the
ATools tokenizer skips a // comment up to '\r' and then two characters).
"""
import argparse
import collections
import csv
import io
import os
import re
import shutil
import sys

sys.stdout.reconfigure(encoding='utf-8')
REPO = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
RES = os.path.join(REPO, 'Data', 'Resource')

EMPTY = '='          # the old tables' "not set" cell (the ATools tokenizer cannot see an empty cell)
unencodable = collections.Counter()


# ---------------------------------------------------------------- reading

def read_csv(rel):
    """Rows (dicts) of a FLTable CSV: '//' and '#' lines are comments, the first other line is the header."""
    with open(os.path.join(RES, rel), encoding='utf-8-sig', newline='') as f:
        text = f.read()
    lines = [l for l in text.splitlines() if not (l.startswith('//') or l.startswith('#'))]
    reader = csv.reader(io.StringIO('\n'.join(lines)))
    header = next(reader)
    return header, [dict(zip(header, r + [''] * (len(header) - len(r)))) for r in reader if any(c != '' for c in r)]


def read_defines():
    """NAME -> int of the define headers of Define/DefineList.csv (only plain number / hex values)."""
    d = {}
    _, rows = read_csv('Define/DefineList.csv')
    for r in rows:
        with open(os.path.join(RES, 'Define', r['file']), 'rb') as f:
            text = f.read().decode('cp949', 'replace')
        for m in re.finditer(r'^\s*#define\s+(\w+)\s+(0x[0-9A-Fa-f]+|\d+)\b', text, re.M):
            d[m.group(1)] = int(m.group(2), 0)
    return d


def read_catalog(language):
    """key -> text of the text catalog: English is the base, another language overrides it."""
    texts = {}
    langs = ['English'] if language == 'English' else ['English', language]
    for lang in langs:
        base = os.path.join('Text', lang)
        if not os.path.exists(os.path.join(RES, base, 'index.csv')):
            continue
        _, idx = read_csv(base + '/index.csv')
        for r in idx:
            if not os.path.exists(os.path.join(RES, base, r['file'])):
                continue
            _, rows = read_csv(base + '/' + r['file'])
            for t in rows:
                texts[t['key']] = t['text']
    return texts


# The columns of the old Spec_Item.txt in their order: (old name, FLTable type, Item/Spec_Item.csv column or None).
# None: the column is gone from the CSV; it is written as "=" (no row had a value), or as the one value every row had
# (SPEC_ITEM_CONST, set by the loader).
SPEC_ITEM_LEGACY = [
    ('version', 'INT', 'version'), ('id', 'SYMBOL', 'id'), ('name', 'STRING', 'name'), ('dwNum', 'SYMBOL', None),
    ('dwPackMax', 'SYMBOL', 'pack_max'), ('dwItemKind1', 'SYMBOL', 'item_kind1'), ('dwItemKind2', 'SYMBOL', 'item_kind2'),
    ('dwItemKind3', 'SYMBOL', 'item_kind3'), ('dwItemJob', 'SYMBOL', 'job'), ('bPermanence', 'SYMBOL', 'permanent'),
    ('dwUseable', 'SYMBOL', 'usable'), ('dwItemSex', 'SYMBOL', 'sex'), ('dwCost', 'SYMBOL', 'cost'),
    ('dwEndurance', 'SYMBOL', 'endurance'), ('nAbrasion', 'SYMBOL', 'abrasion'), ('nMaxRepair', 'SYMBOL', 'max_repair'),
    ('dwHanded', 'SYMBOL', 'handed'), ('dwFlag', 'SYMBOL', 'flag'), ('dwParts', 'SYMBOL', 'parts'),
    ('dwPartsub', 'SYMBOL', 'parts_sub'), ('bPartsFile', 'SYMBOL', 'parts_file'), ('dwExclusive', 'SYMBOL', 'exclusive'),
    ('dwBasePartsIgnore', 'SYMBOL', 'base_parts_ignore'), ('dwItemLV', 'SYMBOL', 'item_level'), ('dwItemRare', 'SYMBOL', 'rare'),
    ('dwShopAble', 'SYMBOL', 'shop_able'), ('nLog', 'SYMBOL', 'log'), ('bCharged', 'SYMBOL', 'charged'),
    ('dwLinkKindBullet', 'SYMBOL', 'link_kind_bullet'), ('dwLinkKind', 'SYMBOL', 'link_kind'),
    ('dwAbilityMin', 'SYMBOL', 'ability_min'), ('dwAbilityMax', 'SYMBOL', 'ability_max'), ('eItemType', 'SYMBOL', 'element'),
    ('wItemEatk', 'SYMBOL', 'element_atk'), ('dwParry', 'SYMBOL', 'parry'), ('dwblockRating', 'SYMBOL', 'block_rating'),
    ('nAddSkillMin', 'SYMBOL', 'add_skill_min'), ('nAddSkillMax', 'SYMBOL', 'add_skill_max'), ('dwAtkStyle', 'SYMBOL', None),
    ('dwWeaponType', 'SYMBOL', 'weapon_type'), ('dwItemAtkOrder1', 'SYMBOL', 'attack_order1'),
    ('dwItemAtkOrder2', 'SYMBOL', 'attack_order2'), ('dwItemAtkOrder3', 'SYMBOL', 'attack_order3'),
    ('dwItemAtkOrder4', 'SYMBOL', 'attack_order4'), ('tmContinuousPain', 'SYMBOL', None),
    ('nShellQuantity', 'SYMBOL', 'shell_quantity'), ('dwRecoil', 'SYMBOL', None), ('dwLoadingTime', 'SYMBOL', 'loading_time'),
    ('nAdjHitRate', 'SYMBOL', None), ('fAttackSpeed', 'FLOAT', 'attack_speed'), ('dwDmgShift', 'SYMBOL', None),
    ('dwAttackRange', 'SYMBOL', 'attack_range'), ('nProbability', 'SYMBOL', 'apply_prob_100'),
    ('dwDestParam0', 'SYMBOL', 'dest_param0'), ('dwDestParam1', 'SYMBOL', 'dest_param1'),
    ('dwDestParam2', 'SYMBOL', 'dest_param2'), ('dwDestParam3', 'SYMBOL', 'dest_param3'),
    ('dwDestParam4', 'SYMBOL', 'dest_param4'), ('dwDestParam5', 'SYMBOL', 'dest_param5'),
    ('nAdjParamVal0', 'SYMBOL', 'adj_param_val0'), ('nAdjParamVal1', 'SYMBOL', 'adj_param_val1'),
    ('nAdjParamVal2', 'SYMBOL', 'adj_param_val2'), ('nAdjParamVal3', 'SYMBOL', 'adj_param_val3'),
    ('nAdjParamVal4', 'SYMBOL', 'adj_param_val4'), ('nAdjParamVal5', 'SYMBOL', 'adj_param_val5'),
    ('dwChgParamVal0', 'SYMBOL', None), ('dwChgParamVal1', 'SYMBOL', None), ('dwChgParamVal2', 'SYMBOL', None),
    ('dwChgParamVal3', 'SYMBOL', None), ('dwChgParamVal4', 'SYMBOL', None), ('dwChgParamVal5', 'SYMBOL', None),
    ('nDestData10', 'SYMBOL', 'dest_data0'), ('nDestData11', 'SYMBOL', None), ('nDestData12', 'SYMBOL', None),
    ('nDestData13', 'SYMBOL', None), ('nDestData14', 'SYMBOL', None), ('nDestData15', 'SYMBOL', None),
    ('dwActiveSkill', 'SYMBOL', 'active_skill'), ('dwActiveSkillLv', 'SYMBOL', 'active_skill_level'),
    ('dwActiveSkillRate', 'SYMBOL', 'active_skill_prob_100'), ('dwReqMp', 'SYMBOL', 'req_mp'), ('dwReqFp', 'SYMBOL', None),
    ('dwReqDisLV', 'SYMBOL', None), ('dwReSkill1', 'SYMBOL', None), ('dwReSkillLevel1', 'SYMBOL', None),
    ('dwReSkill2', 'SYMBOL', None), ('dwReSkillLevel2', 'SYMBOL', None), ('dwSkillReadyType', 'SYMBOL', 'skill_ready_type'),
    ('dwSkillReady', 'SYMBOL', 'skill_ready'), ('_dwSkillRange', 'SYMBOL', 'skill_range'),
    ('dwSfxElemental', 'SYMBOL', 'sfx_elemental'), ('dwSfxObj', 'SYMBOL', 'sfx_obj'), ('dwSfxObj2', 'SYMBOL', 'sfx_obj2'),
    ('dwSfxObj3', 'SYMBOL', 'sfx_obj3'), ('dwSfxObj4', 'SYMBOL', None), ('dwSfxObj5', 'SYMBOL', 'sfx_obj5'),
    ('dwUseMotion', 'SYMBOL', 'use_motion'), ('dwCircleTime', 'SYMBOL', 'circle_time'), ('dwSkillTime', 'SYMBOL', 'skill_time'),
    ('dwExeTarget', 'SYMBOL', 'exe_target'), ('dwUseChance', 'SYMBOL', 'use_when'), ('dwSpellRegion', 'SYMBOL', 'spell_region'),
    ('dwSpellType', 'SYMBOL', None), ('dwReferStat1', 'SYMBOL', 'refer_stat1'), ('dwReferStat2', 'SYMBOL', 'refer_stat2'),
    ('dwReferTarget1', 'SYMBOL', 'refer_target1'), ('dwReferTarget2', 'SYMBOL', 'refer_target2'),
    ('dwReferValue1', 'SYMBOL', 'refer_value1'), ('dwReferValue2', 'SYMBOL', None), ('dwSkillType', 'SYMBOL', None),
    ('nItemResistElecricity', 'FLOAT', 'resist_electricity'), ('nItemResistFire', 'FLOAT', 'resist_fire'),
    ('nItemResistWind', 'FLOAT', None), ('nItemResistWater', 'FLOAT', 'resist_water'), ('nItemResistEarth', 'FLOAT', None),
    ('nEvildoing', 'SYMBOL', 'evildoing'), ('dwExpertLV', 'SYMBOL', None), ('dwExpertMax', 'SYMBOL', None),
    ('dwSubDefine', 'SYMBOL', 'sub_define'), ('dwExp', 'SYMBOL', None), ('dwComboStyle', 'SYMBOL', 'combo_style'),
    ('fFlightSpeed', 'FLOAT', 'flight_speed'), ('fFlightLRAngle', 'FLOAT', 'flight_lr_angle'),
    ('fFlightTBAngle', 'FLOAT', 'flight_tb_angle'), ('dwFlightLimit', 'SYMBOL', 'flight_limit'),
    ('dwFFuelReMax', 'SYMBOL', 'flight_fuel_max'), ('dwAFuelReMax', 'SYMBOL', 'accel_fuel_max'),
    ('dwFuelRe', 'SYMBOL', 'fuel_recharge'), ('dwLimitLevel1', 'SYMBOL', 'limit_level1'), ('nReflect', 'SYMBOL', 'reflect'),
    ('dwSndAttack1', 'SYMBOL', 'sound_attack1'), ('dwSndAttack2', 'SYMBOL', 'sound_attack2'), ('szIcon', 'STRING', 'icon'),
    ('dwQuestId', 'SYMBOL', 'quest_id'), ('szTextFileName', 'STRING', 'text_file'), ('szCommand', 'STRING', 'description'),
    ('nMinLimitLevel', 'SYMBOL', 'min_level'), ('nMaxLimitLevel', 'SYMBOL', 'max_level'), ('nItemGroup', 'SYMBOL', 'item_group'),
    ('nUseLimitGroup', 'SYMBOL', 'use_limit_group'), ('nMaxDuplication', 'SYMBOL', 'max_duplication'),
    ('nEffectValue', 'SYMBOL', 'effect_value'), ('nTargetMinEnchant', 'SYMBOL', 'target_min_enchant'),
    ('nTargetMaxEnchant', 'SYMBOL', 'target_max_enchant'), ('bResetBind', 'SYMBOL', 'reset_bind'),
    ('nBindCondition', 'SYMBOL', 'bind_condition'), ('nResetBindCondition', 'SYMBOL', 'reset_bind_condition'),
    ('dwHitActiveSkillId', 'SYMBOL', 'hit_skill'), ('dwHitActiveSkillLv', 'SYMBOL', 'hit_skill_level'),
    ('dwHitActiveSkillProb', 'SYMBOL', 'hit_skill_prob_10k'), ('dwHitActiveSkillTarget', 'SYMBOL', 'hit_skill_target'),
    ('dwDamageActiveSkillId', 'SYMBOL', 'damage_skill'), ('dwDamageActiveSkillLv', 'SYMBOL', 'damage_skill_level'),
    ('dwDamageActiveSkillProb', 'SYMBOL', 'damage_skill_prob_10k'),
    ('dwDamageActiveSkillTarget', 'SYMBOL', 'damage_skill_target'), ('dwEquipActiveSkillId', 'SYMBOL', None),
    ('dwEquipActiveSkillLv', 'SYMBOL', None), ('dwGeneralEnchantMode', 'SYMBOL', 'general_enchant_mode'),
    ('dwAttributeEnchantMode', 'SYMBOL', 'attribute_enchant_mode'), ('dwGemEnchantMode', 'SYMBOL', 'gem_enchant_mode'),
    ('dwPiercingMode', 'SYMBOL', 'piercing_mode'), ('dwRandomOptionMode', 'SYMBOL', 'random_option_mode'),
    ('bAbsoluteTime', 'SYMBOL', 'absolute_time'), ('dwItemGrade', 'SYMBOL', 'grade'), ('bCanTrade', 'SYMBOL', 'can_trade'),
    ('dwMainCategory', 'SYMBOL', 'main_category'), ('dwSubCategory', 'SYMBOL', 'sub_category'),
    ('bCanHaveServerTransform', 'SYMBOL', 'can_have_server_transform'), ('bCanSavePotion', 'SYMBOL', 'can_save_potion'),
    ('bCanLooksChange', 'SYMBOL', 'can_looks_change'), ('bIsLooksChangeMaterial', 'SYMBOL', 'is_looks_change_material'),
]
SPEC_ITEM_CONST = {'dwNum': '1', 'nItemResistWind': '0', 'nItemResistEarth': '0'}


# ---------------------------------------------------------------- writing

def write(out, name, lines, encoding):
    """Write lines with CRLF; encoding 'utf-16' (BOM), 'ascii' (falls back to cp949) or 'cp949'."""
    text = '\r\n'.join(lines) + '\r\n'
    path = os.path.join(out, name)
    os.makedirs(os.path.dirname(path), exist_ok=True)
    if encoding == 'utf-16':
        data = b'\xff\xfe' + text.encode('utf-16-le')
    else:
        for ch in set(text):
            try:
                ch.encode('cp949')
            except UnicodeEncodeError:
                unencodable[(name, ch)] += text.count(ch)
        data = text.encode('cp949', 'replace')
    with open(path, 'wb') as f:
        f.write(data)
    return name


def q(s):
    return '"' + s.replace('"', "'") + '"'


def cell(v):
    return v if v != '' else EMPTY


# ---------------------------------------------------------------- the files

TYPE_NAMES = {'OT_OBJ': 'obj', 'OT_CTRL': 'ctrl', 'OT_SFX': 'sfx', 'OT_ITEM': 'item', 'OT_MOVER': 'mvr',
              'OT_REGION': 'region', 'OT_SHIP': 'ship', 'OT_PATH': 'Path'}


def nest(lines, stack, path, indent0):
    """Close and open the folder blocks so that stack becomes path."""
    common = 0
    while common < len(stack) and common < len(path) and stack[common] == path[common]:
        common += 1
    while len(stack) > common:
        stack.pop()
        lines.append('\t' * (indent0 + len(stack)) + '}')
    for name in path[common:]:
        lines.append('\t' * (indent0 + len(stack)) + q(name))
        lines.append('\t' * (indent0 + len(stack)) + '{')
        stack.append(name)


def model_scripts(defines):
    """mdlObj.inc (the OT_OBJ background objects) and mdlDyna.inc (every other type), as the runtime had them split."""
    _, models = read_csv('Model/Models.csv')
    _, motions = read_csv('Model/ModelMotions.csv')

    def key(t, index):
        return (t, defines.get(index, int(index) if re.fullmatch(r'-?\d+', index) else index))
    mot = collections.defaultdict(list)
    for m in motions:
        mot[key(m['type'], m['index'])].append(m)

    files = {}
    by_type = collections.OrderedDict()
    for r in models:
        by_type.setdefault(r['type'], []).append(r)
    for t, rows in by_type.items():
        lines = files.setdefault('mdlObj.inc' if t == 'OT_OBJ' else 'mdlDyna.inc', [
            '// Model Script (written by scripts/data/export-legacy.py from Model/Models.csv and Model/ModelMotions.csv)',
            '// szName, iObject, dwModelType, szPart, bFly, dwDistant, bPick, fScale, bTrans, bShadow, nTextureEx, bRenderFlag',
            ''])
        lines.append('%s %d' % (q(TYPE_NAMES.get(t, t)), defines[t]))
        lines.append('{')
        stack = []
        for r in rows:
            nest(lines, stack, [g for g in r['group'].split('/') if g] if r['group'] else [], 1)
            ind = '\t' * (1 + len(stack))
            vals = [r['index'], r['model_type'], q(r['part']), r['fly'], r['distant'], r['pick'], r['scale'],
                    r['trans'], r['shadow'], r['texture_ex'], r['render_flag']]
            lines.append(ind + q(r['name']) + ' ' + ' '.join(v if v != '' else '0' for v in vals))
            ms = mot.get(key(t, r['index']))
            if ms is not None:
                lines.append(ind + '{')
                for m in ms:
                    if m['motion'] == '' and m['id'] in ('', '0'):
                        continue                    # the one empty motion list (an empty block)
                    lines.append(ind + '\t' + q(m['motion']) + ' ' + m['id'])
                lines.append(ind + '}')
        nest(lines, stack, [], 1)
        lines.append('}')
    return files


def terrain_script():
    _, rows = read_csv('Model/Terrains.csv')
    lines = ['// Terrain Script (written by scripts/data/export-legacy.py from Model/Terrains.csv)',
             '// a group is "name" <number of water lists>, a water list "name" <number of frames>, a terrain id 0 "texture" block "sound"',
             '']
    water_lists = collections.OrderedDict()          # top group -> water list -> frame count
    for r in rows:
        if r['water']:
            top = r['group'].split('/')[0]
            water_lists.setdefault(top, collections.OrderedDict())
            water_lists[top][r['water']] = water_lists[top].get(r['water'], 0) + 1
    # The ATools parser (like the old game one) reads a block's sub groups before its terrains: a terrain line followed by
    # a group header is misread. So each block is written as its groups first, then its terrains (the order of the old file).
    def node():
        return {'groups': collections.OrderedDict(), 'rows': []}
    root = node()
    for r in rows:
        n = root
        for g in [g for g in r['group'].split('/') if g] if r['group'] else []:
            n = n['groups'].setdefault(g, node())
        n['rows'].append(r)

    def emit(n, path):
        ind = '  ' * len(path)
        for name, child in n['groups'].items():
            count = len(water_lists.get(name, {})) if not path else water_lists.get(path[0], {}).get(name, 0)
            lines.append(ind + '%s %d' % (q(name), count))
            lines.append(ind + '{')
            emit(child, path + [name])
            lines.append(ind + '}')
        for r in n['rows']:
            lines.append(ind + '%s 0 %s %s %s' % (r['id'], q(r['texture']), r['block'] or '0', q(r['sound'])))
    emit(root, [])
    return lines


# propMover.txt: the old columns in their order -> the propMover.csv column (None: no column any more, written as "=").
# The old file had six virtual item columns after bKillable that the game never read (dropped in d2682874); the columns
# that were empty in every row were dropped from the CSV, and 'comment' (a text id nothing read) became 'note' (a remark,
# not written here). The CSV's 'flags' (last column) is not in the old file.
MOVER_LEGACY = [
    ('id', 'id'), ('name', 'name'), ('dwAI', 'ai'), ('dwStr', 'str'), ('dwSta', 'sta'), ('dwDex', 'dex'), ('dwInt', 'int'),
    ('dwHR', 'hit_rate'), ('dwER', 'evasion_rate'), ('dwRace', None), ('dwBelligerence', 'belligerence'), ('dwGender', None),
    ('dwLevel', 'level'), ('dwFlightLevel', 'flight_level'), ('dwSize', None), ('dwClass', 'rank'), ('bIfParts', 'has_parts'),
    ('nChaotic', 'chaotic'), ('dwUseable', 'usable'), ('dwActionRadius', None), ('dwAtkMin', 'atk_min'), ('dwAtkMax', 'atk_max'),
    ('dwAtk1', 'attack_item1'), ('dwAtk2', 'attack_item2'), ('dwAtk3', 'attack_item3'), ('dwAtk4', 'attack_item4'), ('fFrame', 'frame'),
    ('dwOrthograde', 'orthograde'), ('dwThrustRate', None), ('dwChestRate', None), ('dwHeadRate', None), ('dwArmRate', None),
    ('dwLegRate', None), ('dwAttackSpeed', 'attack_speed'), ('dwReAttackDelay', 'reattack_delay'), ('dwAddHp', 'add_hp'),
    ('dwAddMp', 'add_mp'), ('dwNaturalArmor', 'natural_armor'), ('nAbrasion', 'abrasion'), ('nHardness', 'hardness'),
    ('dwAdjAtkDelay', None), ('eElementType', 'element_type'), ('wElementAtk', 'element_atk'), ('dwHideLevel', 'hide_level'),
    ('fSpeed', 'speed'), ('dwShelter', None), ('dwFlying', 'flying'), ('dwJumpIng', None), ('dwAirJump', None), ('bTaming', None),
    ('dwResisMgic', 'resist_magic'), ('nResistElecricity', 'resist_electricity'), ('nResistFire', 'resist_fire'),
    ('nResistWind', 'resist_wind'), ('nResistWater', 'resist_water'), ('nResistEarth', 'resist_earth'), ('dwCash', 'cash'),
    ('dwSourceMaterial', 'source_material'), ('dwMaterialAmount', 'material_amount'), ('dwCohesion', None),
    ('dwHoldingTime', 'holding_time'), ('dwCorrectionValue', 'correction_value'), ('nExpValue', 'exp'), ('nFxpValue', 'fxp'),
    ('nBodyState', 'body_state'), ('dwAddAbility', None), ('bKillable', 'killable'),
    ('dwVirtItem1', None), ('dwVirtType1', None), ('dwVirtItem2', None), ('dwVirtType2', None), ('dwVirtItem3', None), ('dwVirtType3', None),
    ('dwSndAtk1', None), ('dwSndAtk2', None), ('dwSndDie1', None), ('dwSndDie2', None), ('dwSndDmg1', 'sound_damage1'),
    ('dwSndDmg2', 'sound_damage2'), ('dwSndDmg3', None), ('dwSndIdle1', 'sound_idle1'), ('dwSndIdle2', None), ('comment', None),
    ('dwAreaColor', 'area_color'), ('szMarkFileName', 'mark_file'), ('nMadrigalGiftPoint', 'madrigal_gift_point'),
]
MOVER_NEW = ['flags', 'note']


def prop_mover():
    header, rows = read_csv('Mover/propMover.csv')
    known = {n for _, n in MOVER_LEGACY if n} | set(MOVER_NEW)
    unknown = [c for c in header if c not in known]
    if unknown:
        sys.exit('propMover.csv columns export-legacy.py does not map: %s' % unknown)
    lines = ['// propMover (written by scripts/data/export-legacy.py from Mover/propMover.csv; "=" = not set)',
             '//' + '\t'.join(old for old, _ in MOVER_LEGACY)]
    for r in rows:
        lines.append('\t'.join(cell(r.get(new, '')) if new else EMPTY for _, new in MOVER_LEGACY))
    return lines


def prop_item():
    header, rows = read_csv('Item/Spec_Item.csv')
    known = {new for _, _, new in SPEC_ITEM_LEGACY if new}
    missing = [c for c in header if c not in known]
    if missing:
        sys.exit('Spec_Item.csv columns export-legacy.py does not map: %s' % missing)
    lines = ['// propItem (written by scripts/data/export-legacy.py from Item/Spec_Item.csv, old Spec_Item.txt column order; "=" = not set)',
             '//' + '\t'.join(old for old, _, _ in SPEC_ITEM_LEGACY)]
    for r in rows:
        out = []
        for old, typ, new in SPEC_ITEM_LEGACY:
            v = r.get(new, '') if new else SPEC_ITEM_CONST.get(old, '')
            if typ == 'STRING' and old not in ('name', 'szCommand'):
                out.append(q(v))            # file names (szIcon, szTextFileName)
            else:
                out.append(cell(v))
        lines.append('\t'.join(out))
    return lines


def character_script():
    _, npcs = read_csv('NPC/Npcs.csv')
    linked = {}
    for name in ('NpcEquipment', 'NpcLanguages', 'NpcMenus', 'NpcShopTabs', 'NpcShopItems', 'NpcShopFixedItems',
                 'NpcBuffs', 'NpcTeleports'):
        d = collections.defaultdict(list)
        for r in read_csv('NPC/%s.csv' % name)[1]:
            d[r['npc']].append(r)
        linked[name] = d
    lines = ['// NPC script (written by scripts/data/export-legacy.py from NPC/Npcs.csv and the NPC/Npc*.csv tables)',
             '// Only SetEquip, SetFigure and SetName (or m_szName) are read by ATools; the rest is kept for reference.',
             '']
    for n in npcs:
        k = n['key']
        body = []
        eq = [r['item'] for r in linked['NpcEquipment'][k]]
        if eq:
            body.append('SetEquip( %s );' % ', '.join(eq))
        if n['mover']:
            body.append('SetFigure( %s, %s, %s, %s );' % (n['mover'], n['hair_mesh'] or '0', n['hair_color'] or '0', n['head_mesh'] or '0'))
        if n['structure']:
            body.append('m_nStructure= %s;' % n['structure'])
        if n['music']:
            body.append('SetMusic( %s );' % n['music'])
        if n['forced_menu'] == '1':
            body.append('SetForceMenu();')
        if n['ignore_purchase_tax'] == '1':
            body.append('SetIgnorePurchaseTax();')
        if n['vendor_type']:
            body.append('SetVenderType(%s);' % n['vendor_type'])
        for r in linked['NpcLanguages'][k]:
            body.append('SetLang( %s );' % r['lang'])
        if n['output'] != '':
            body.append('SetOutput( %s );' % ('true' if n['output'] == '1' else 'false'))
        for r in linked['NpcMenus'][k]:
            note = ' // teleports to %s %s %s' % (r['world'], r['x'], r['z']) if r['world'] else ''
            if r['lang']:
                body.append('AddMenuLang( %s, 0, %s );%s' % (r['lang'], r['menu'], note))
            else:
                body.append('AddMenu( %s );%s' % (r['menu'], note))
        for r in linked['NpcShopTabs'][k]:
            if r['lang']:
                body.append('AddVendorSlotLang( %s, 0, %s, %s );' % (r['lang'], r['slot'], r['name']))
            else:
                body.append('AddVendorSlot( %s, %s );' % (r['slot'], r['name']))
        for r in linked['NpcShopItems'][k]:
            args = ', '.join(r[c] or '0' for c in ('slot', 'kind3', 'job', 'unique_min', 'unique_max', 'total'))
            if r['lang']:
                body.append('AddVendorItemLang( %s, 0, %s );' % (r['lang'], args))
            else:
                body.append('AddVendorItem( %s );' % args)
        for r in linked['NpcShopFixedItems'][k]:
            body.append('AddVenderItem2( %s, %s );' % (r['slot'], r['item']))
        for r in linked['NpcBuffs'][k]:
            body.append('SetBuffSkill( %s );' % ', '.join(r[c] for c in ('skill', 'level', 'min_player_level', 'max_player_level', 'time')))
        for r in linked['NpcTeleports'][k]:
            body.append('AddTeleport( %s, %s );%s' % (r['x'], r['z'], ' //' + r['comment'] if r['comment'] else ''))
        if n['image']:
            body.append('SetImage( %s );' % n['image'])
        if n['dialog']:
            body.append('m_szDialog= %s;' % q(n['dialog']))
        lines.append(k)
        lines.append('{')
        lines.append('\tsetting')
        lines.append('\t{')
        lines.extend('\t\t' + b for b in body)
        lines.append('\t}')
        if n['name']:
            lines.append('\tSetName( %s );' % n['name'])
        lines.append('}')
        lines.append('')
    return lines


def strings_file(texts):
    lines = ['// IDS_ texts for ATools (written by scripts/data/export-legacy.py from the text catalog Text/<language>/*.csv)']
    for k, v in texts.items():
        if len(k) > 3 and k.startswith('IDS'):
            lines.append('%s\t%s' % (k, v))
    return lines


def resdata(texts):
    """resData.inc and resData.txt.txt in the v21 (__VER >= 19) shape: window icon field and control RGB colours."""
    _, windows = read_csv('Window/Windows.csv')
    _, controls = read_csv('Window/Controls.csv')
    by_win = collections.defaultdict(list)
    for c in controls:
        by_win[c['window']].append(c)
    inc = ['// window resource script']
    used = []
    for w in windows:
        inc.append('%s %s %s %s %s %s %s %s' % (w['id'], q(w['texture']), q(w['default_image']), w['tile'] or '0',
                                                w['width'] or '0', w['height'] or '0', w['style'] or '0', w['d3d_format'] or '0'))
        inc += ['{', '// Title String', w['title'], '}', '{', '// Help Key', w['help'], '}', '{']
        used += [w['title'], w['help']]
        for c in by_win.get(w['id'], []):
            vals = [c[x] or '0' for x in ('tile', 'left', 'top', 'right', 'bottom', 'style', 'visible', 'group',
                                           'disabled', 'tab_stop', 'color_r', 'color_g', 'color_b')]
            inc.append('    %s %s %s %s' % (c['type'], c['id'], q(c['texture']), ' '.join(vals)))
            inc += ['    {', '    // Title String', c['title'], '    }', '    {', '    // ToolTip', c['tooltip'], '    }']
            used += [c['title'], c['tooltip']]
        inc += ['', '}']
    txt = []
    seen = set()
    for k in used:                      # the window texts in script order, as the GUIEditor writes them
        if k and k not in seen:
            seen.add(k)
            txt.append('%s\t%s' % (k, texts.get(k, '')))
    for k, v in texts.items():          # texts of the window table no window uses any more
        if k.startswith('IDS_RESDATA_') and k not in seen:
            seen.add(k)
            txt.append('%s\t%s' % (k, v))
    return inc, txt


def world_texts(language):
    """world -> lines of its <world>.txt.txt (the region texts the WorldEditor reads next to the .rgn), in catalog order."""
    worlds = {}
    langs = ['English'] if language == 'English' else ['English', language]
    for lang in langs:
        base = os.path.join('Text', lang)
        if not os.path.exists(os.path.join(RES, base, 'index.csv')):
            continue
        _, idx = read_csv(base + '/index.csv')
        for r in idx:
            m = re.fullmatch(r'World/(\w+)\.csv', r['file'])
            if not m or not os.path.exists(os.path.join(RES, base, r['file'])):
                continue
            _, rows = read_csv(base + '/' + r['file'])
            texts = worlds.setdefault(m.group(1), {})
            for t in rows:
                if lang == 'English' or t['key'] in texts:
                    texts[t['key']] = t['text']
    return {w: ['%s\t%s' % kv for kv in t.items()] for w, t in worlds.items()}


def sound_script():
    _, rows = read_csv('Audio/Sounds.csv')
    return ['%-32s %s' % (r['id'], q(r['file'])) for r in rows]


README = r"""ATools working set (written by scripts/data/export-legacy.py; do not edit here, it is overwritten)
=================================================================================================

ATools (Source/ToolSource/ATools, built elsewhere: VS 2019 + Qt 5.13.1 + DirectX SDK) reads the old pre-CSV formats from
the folder its executable is in. This folder holds every such table, written from today's data:

  Masquerade.prj      the project file of the WorldEditor (define headers, strings.txt, the files below)
  *.h                 copies of the define headers of Data/Resource/Define (DefineList.csv); WndStyle.h = defineWndStyle.h,
                      resData.h = ResData.h (the GUIEditor and the ModelEditor load them by these names)
  strings.txt         every IDS_ text of the text catalog (Text/%(language)s + English), "IDS_x<tab>text"
  mdlObj.inc          background object models (Model/Models.csv, type OT_OBJ)
  mdlDyna.inc         all other models with their motions (Model/Models.csv + Model/ModelMotions.csv)
  Terrain.inc         terrain textures and the water animation lists (Model/Terrains.csv)
  propMover.txt       Mover/propMover.csv in the old column order (positional, "=" = not set)
  propItem.txt        Item/Spec_Item.csv in the old Spec_Item.txt column order (positional, "=" = not set)
  character.inc       the NPCs (NPC/Npcs.csv and the NPC/Npc*.csv tables)
  resData.inc         window layouts for the GUIEditor (Window/Windows.csv + Window/Controls.csv)
  resData.txt.txt     the window texts (Text/%(language)s/Tables/Windows.csv)
  Client/sound.inc    the sound list of the ModelEditor (Audio/Sounds.csv)
  World/<w>/<w>.txt.txt  the region titles and descriptions of each world that has texts (Text/%(language)s/World/<w>.csv);
                      copied over Assets/World they sit next to the world files, where the WorldEditor reads them

How to use it
-------------
1. Put the ATools executables (WorldEditor.exe, GUIEditor.exe, ModelEditor.exe, their Qt DLLs and Plugins folder) in
   Data/Resource/Assets (git-ignored; it holds the asset folders Model, World, Theme, Weather, Sound, SFX ... ATools
   loads by relative path), or in any folder that has those asset folders (copies or directory junctions).
2. Copy the content of this folder next to them (World/ merges into the World asset folder).
3. Start the editor. The WorldEditor reads Masquerade.prj, the GUIEditor resData.*, WndStyle.h, the ModelEditor
   defineSound.h and Client/sound.inc.
4. After editing, bring the saved files back into the data:
       py -3 -I scripts/data/import-legacy.py --dry-run      (shows what would change)
       py -3 -I scripts/data/import-legacy.py                (writes it; --from DIR if ATools is not in Data/Resource/Assets)
   It reads the GUIEditor files (resData.inc, resData.txt.txt, resData.h) into Window/Windows.csv, Window/Controls.csv,
   Text/<language>/Tables/Windows.csv and Define/ResData.h, and each World/<w>/<w>.txt.txt into Text/<language>/World/<w>.csv.
   Then export again, so this folder matches the data.

What is approximate / one way
-----------------------------
- Only the GUIEditor files and the world texts flow back (import-legacy.py). Everything else ATools saves is an asset the
  game reads as it is: a world (.wld/.rgn/.dyo/.pat/.cnt/.lnd), a model (.o3d/.ani/.chr), an effect (.sfx). The tables
  exported for display only (propMover, propItem, character, models, terrains, sounds, strings) are not read back: the
  editors do not save them; change those in the CSV files and export again.
- The WorldEditor renumbers the region texts of a world when it saves it (IDS_<WORLD>_WLD_000000 ... in region order, the
  world name without its digits) and writes the new keys into the .rgn: the import replaces the world's text file with
  the saved keys and stops if one of them is used by another file of the catalog.
- resData.inc is written in the v21 shape (the window icon field after the texture and the RGB colour of each
  control), which the GUIEditor reads only when built with __VER >= 19 (ATools Common/Common.h defines __VER 15). Build
  the GUIEditor with __VER 19 or newer to edit these windows.
- The define headers are copies: edit the ones in Data/Resource/Define, then export again.
- propMover.txt: the old columns in the old order and with the old names; the columns the game dropped (the six virtual
  item columns, those empty in every row, the comment text id) are written as "="; the CSV's flags and note columns are
  left out (the old file had none). ATools reads id, name, AI, belligerence and the fly flag.
- propItem.txt: every item of Spec_Item.csv, also those whose version is above the game version. ATools reads
  version, id, name and the equip part.
- character.inc: one file for the NPCs of the three old character*.inc files. Menus with a teleport target and other
  settings that the old scripts never had are written with a comment; ATools reads only the name, the figure and the
  equipment.
- Folders of the model and terrain trees come from the group column; an empty folder of the old scripts is gone.
- Encoding: %(encoding_note)s
"""


def main():
    global RES
    ap = argparse.ArgumentParser(description=__doc__.split('\n')[0])
    ap.add_argument('--out', default=os.path.join(REPO, 'Output', 'atools'))
    ap.add_argument('--language', default='English')
    ap.add_argument('--encoding', choices=('utf-16', 'cp949'), default='utf-16')
    ap.add_argument('--res', default=RES, help='the data folder to read (default Data/Resource; tests use a copy)')
    a = ap.parse_args()
    RES = os.path.abspath(a.res)
    out = os.path.abspath(a.out)
    os.makedirs(out, exist_ok=True)
    text_enc = a.encoding
    table_enc = 'ascii' if a.encoding == 'utf-16' else 'cp949'

    defines = read_defines()
    texts = read_catalog(a.language)
    written = []

    # define headers, as they are (ATools reads '#define NAME number|0xhex')
    _, deflist = read_csv('Define/DefineList.csv')
    alias = {'defineWndStyle.h': 'WndStyle.h', 'ResData.h': 'resData.h'}
    for r in deflist:
        src = os.path.join(RES, 'Define', r['file'])
        shutil.copyfile(src, os.path.join(out, alias.get(r['file'], r['file'])))
        written.append(alias.get(r['file'], r['file']))

    prj = ['// ATools project file (written by scripts/data/export-legacy.py; the define headers are those of Define/DefineList.csv)',
           'project    "MUDRA"', '']
    prj += ['define     %s' % q(alias.get(r['file'], r['file'])) for r in deflist]
    prj += ['', 'string     "strings.txt"', '',
            'model      "mdlObj.inc"', 'model      "mdlDyna.inc"', 'terrain    "Terrain.inc"', '',
            'propMover  "propMover.txt"', 'propItem   "propItem.txt"', '', 'character  "character.inc"']
    written.append(write(out, 'Masquerade.prj', prj, table_enc))

    written.append(write(out, 'strings.txt', strings_file(texts), text_enc))
    for name, lines in model_scripts(defines).items():
        written.append(write(out, name, lines, text_enc))
    written.append(write(out, 'Terrain.inc', terrain_script(), text_enc))
    written.append(write(out, 'propMover.txt', prop_mover(), table_enc))
    written.append(write(out, 'propItem.txt', prop_item(), table_enc))
    written.append(write(out, 'character.inc', character_script(), text_enc))
    inc, txt = resdata(texts)
    written.append(write(out, 'resData.inc', inc, text_enc))
    written.append(write(out, 'resData.txt.txt', txt, text_enc))
    written.append(write(out, os.path.join('Client', 'sound.inc'), sound_script(), text_enc))
    worlds = world_texts(a.language)
    for name, lines in worlds.items():
        write(out, os.path.join('World', name, name + '.txt.txt'), lines, text_enc)
    written.append('World/<w>/<w>.txt.txt (%d worlds)' % len(worlds))

    note = ('UTF-16LE with BOM for the scripts and texts (locale independent), ASCII for the prj and prop tables.'
            if a.encoding == 'utf-16' else
            'CP949 (written with --encoding cp949): ATools decodes it with the system code page, so it reads right only '
            'on a Korean Windows locale; %d characters could not be encoded and are "?".' % sum(unencodable.values()))
    readme = README % {'language': a.language, 'encoding_note': note}
    with open(os.path.join(out, 'README.txt'), 'wb') as f:
        f.write(readme.replace('\n', '\r\n').encode('utf-8'))
    written.append('README.txt')

    print('wrote %d files to %s' % (len(written), out))
    for w in written:
        print('  ' + w)
    if unencodable:
        print('characters CP949 cannot hold (written as ?): %d' % sum(unencodable.values()))
        for (name, ch), n in sorted(unencodable.items()):
            print('  %s U+%04X %r x%d' % (name, ord(ch), ch, n))


if __name__ == '__main__':
    main()
