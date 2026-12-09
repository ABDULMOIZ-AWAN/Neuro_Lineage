#!/usr/bin/env python3
# Component owner: Owais bin Fahim (independent verification).
"""Validate the frozen production CSV pair or a synthetic legacy fixture.

Usage: python tools/check_dataset.py [--fixture] records.csv edges.csv
Fixture mode accepts a four-column legacy header or the five-column header and
does not impose the frozen production graph or chronological rules.
"""
import argparse
import collections
import csv
import re
import sys

INT_MAX = 2147483647
RECORD_HEADER = ['id', 'title', 'year', 'layer', 'keywords']
LEGACY_HEADER = RECORD_HEADER[:4]
EDGE_HEADER = ['citing_id', 'cited_id']
EXPECTED_PAIRS = {(2, 1): 26, (3, 2): 22, (3, 1): 2,
                  (4, 3): 30, (4, 1): 1, (4, 2): 1}
EXPECTED_L4 = dict(zip(range(401, 411), (1, 3, 2, 5, 4, 4, 3, 3, 4, 3)))


def positive_int(text):
    if not re.fullmatch(r'[0-9]+', text):
        raise ValueError('must be a positive 32-bit integer')
    value = int(text)
    if not 1 <= value <= INT_MAX:
        raise ValueError('must be a positive 32-bit integer')
    return value


def read_rows(path):
    with open(path, encoding='utf-8-sig', newline='') as stream:
        reader = csv.reader(stream, strict=True)
        return [(reader.line_num, row) for row in reader if row and any(x.strip() for x in row)]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--fixture', action='store_true')
    parser.add_argument('records')
    parser.add_argument('edges')
    args = parser.parse_args()
    errors = []
    try:
        record_rows, edge_rows = read_rows(args.records), read_rows(args.edges)
    except (OSError, UnicodeError, csv.Error) as exc:
        print('ERROR: cannot read CSV:', exc)
        return 1
    allowed_headers = [RECORD_HEADER, LEGACY_HEADER] if args.fixture else [RECORD_HEADER]
    if not record_rows or record_rows[0][1] not in allowed_headers:
        errors.append('records: invalid header; expected ' + ('four or five fields' if args.fixture else ','.join(RECORD_HEADER)))
        record_rows = []
    if not edge_rows or edge_rows[0][1] != EDGE_HEADER:
        errors.append('edges: invalid header; expected ' + ','.join(EDGE_HEADER))
        edge_rows = []
    records = {}
    if record_rows:
        fields = len(record_rows[0][1])
        for line, row in record_rows[1:]:
            try:
                if len(row) != fields:
                    raise ValueError(f'expected {fields} fields, got {len(row)}')
                rid, year, layer = (positive_int(row[i]) for i in (0, 2, 3))
                if not row[1].strip():
                    raise ValueError('title is blank')
                if layer not in (1, 2, 3, 4):
                    raise ValueError('layer must be 1..4')
                if fields == 5:
                    tags = row[4].split(';')
                    if any(not t or t != t.strip() for t in tags) or len(tags) != len(set(tags)):
                        raise ValueError('keywords must be nonempty, unique, semicolon-separated tags without surrounding whitespace')
                if rid in records:
                    raise ValueError(f'duplicate ID {rid}')
                records[rid] = (row[1], year, layer)
            except ValueError as exc:
                errors.append(f'{args.records}:{line}: {exc}')
    edges, seen = [], set()
    for line, row in edge_rows[1:]:
        try:
            if len(row) != 2:
                raise ValueError(f'expected 2 fields, got {len(row)}')
            a, b = map(positive_int, row)
            if a not in records or b not in records:
                raise ValueError(f'unknown endpoint in {a}->{b}')
            if a == b:
                raise ValueError(f'self-loop {a}->{b}')
            if (a, b) in seen:
                raise ValueError(f'duplicate edge {a}->{b}')
            if not args.fixture and records[a][1] < records[b][1]:
                raise ValueError(f'citing year earlier than cited year in {a}->{b}')
            seen.add((a, b))
            edges.append((a, b))
        except ValueError as exc:
            errors.append(f'{args.edges}:{line}: {exc}')
    layers = collections.Counter(record[2] for record in records.values())
    pairs = collections.Counter((records[a][2], records[b][2]) for a, b in edges)
    incoming = collections.Counter(b for a, b in edges)
    outgoing = collections.Counter(a for a, b in edges)
    isolated = sorted(i for i in records if not incoming[i] and not outgoing[i])
    print(f'papers: {len(records)}, accepted edges: {len(edges)}')
    print('layer counts:', dict(sorted(layers.items())))
    print('edges per layer pair (citing -> cited):', dict(sorted(pairs.items())))
    print('isolated IDs:', isolated)
    if not args.fixture:
        for ok, message in [
            (len(records) == 38, 'expected 38 papers'),
            (layers == {1: 8, 2: 10, 3: 10, 4: 10}, 'layer counts must be 8/10/10/10'),
            (len(edges) == 82, 'expected 82 edges'),
            (pairs == EXPECTED_PAIRS, 'layer-pair counts or citation direction differ from frozen dataset'),
            (not isolated, 'isolated papers are not permitted in the frozen dataset'),
            (all(incoming[i] > 0 for i, r in records.items() if r[2] == 1), 'a layer 1 paper has zero in-degree'),
            (all(outgoing[i] == count for i, count in EXPECTED_L4.items()), 'IDs 401-410 have incorrect outgoing totals'),
        ]:
            if not ok:
                errors.append(message)
        print('L4 outgoing totals:', {i: outgoing[i] for i in EXPECTED_L4})
    for error in errors:
        print('ERROR:', error)
    print('RESULT:', 'FAILED' if errors else 'OK')
    return 1 if errors else 0


if __name__ == '__main__':
    sys.exit(main())
