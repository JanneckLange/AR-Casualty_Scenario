// Gegenproben zur Verteilung der Massenlage
import test from 'node:test'; import assert from 'node:assert/strict'; import { teile, liesAnteile, STANDARD } from '../modell/verteilung.mjs';
// Zahlen aus der Messliste (schritte/4_mission/plan.md, Abschnitt 6.1). Dieselben misst EV_Messlauf4 im Spiel
const SOLL = { 2: '0/1/1/0/0', 5: '1/1/2/0/1', 12: '2/3/5/1/1', 24: '4/6/9/2/3', 25: '4/6/10/2/3', 40: '6/10/16/3/5' };
for (const [n, soll] of Object.entries(SOLL)) test('Verteilung auf ' + n, () => assert.equal(teile(Number(n)).join('/'), soll));
test('Verteilung: Summe stimmt immer, niemand weicht um eine ganze Figur ab', () => { for (let n = 1; n <= 100; n++) { const z = teile(n), s = STANDARD.reduce((a, b) => a + b); assert.equal(z.reduce((a, b) => a + b), n); z.forEach((x, i) => assert.ok(Math.abs(x - STANDARD[i] * n / s) < 1, `${n}: Klasse ${i}`)); } });
test('Verteilung: ohne Tote, mit einzelnem Fall, ohne Anteile', () => { assert.deepEqual(teile(10, [4, 6, 10, 2, 0]), [2, 3, 4, 1, 0]); assert.deepEqual(teile(4, [0, 0, 0, 0, 0, 1]), [0, 0, 0, 0, 0, 4]); assert.deepEqual(teile(5, [0, 0, 0, 0, 0]), []); assert.deepEqual(teile(3, [-5, 0, 1, 0, 0]), [0, 0, 3, 0, 0]); });
test('Verteilung: fehlende Voreinstellung fällt auf', () => assert.throws(() => liesAnteile('m_iT1 4'), /m_iT2 fehlt/));
