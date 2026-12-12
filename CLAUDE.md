# akunito/rea: our fork of morluto/rea (REA)

This clone is the source pin of Diego's REA sandbox: dotfiles `user/app/rea/rea-agents.nix` builds rea-agents from `github:akunito/rea` at an upstream release commit (6.5.0 = `3b79af28`, held only by tag `rea-agents-6.5.0`, not by `main`). The sandbox itself (rea-case, rea-cli, rea-claude, microVMs, Ghidra image) is dotfiles code in `~/.dotfiles/user/app/rea/`, plan `~/.dotfiles/docs/akunito/plans/rea-sandbox/`, facts in the dotfiles memory `reference_rea_sandbox.md`. To USE REA on a task: the `reverse-engineering` skill. Scope and legal lines: that plan's README "## Legalidad" and the skill; this file adds none.

- `main` = upstream merges + fork-only files (`CLAUDE.md`, `.githooks/`, `scripts/fork/`, `.claude/`). Upstream code changes go on a branch off `upstream/main` without fork files (upstream PRs are parked by Diego). `~/Projects/rea-upstream` is a plain upstream mirror: leave it alone.
- Upstream code follows upstream's `AGENTS.md` / `CONTRIBUTING.md`. No host `npm ci`: node tooling runs in docker (`gate --full`).
- Bumping REA: push the upstream release tag to origin, merge upstream into `main`, then in dotfiles bump rev/hash/npmDepsHash/version in `rea-agents.nix` (re-read the version-banner gotcha in `reference_rea_sandbox.md`), `sync-user.sh`, then verify below.

## Gate
`scripts/fork/gate`: self-test of the fork checks, fork delta vs `upstream/main`, dotfiles pin held by an origin tag (~2 s). `scripts/fork/gate --full` adds upstream's `npm run check:fast` (typecheck + lint) in docker (~25 s warm). Pre-push hook, once per clone: `git config core.hooksPath .githooks`.

## Verify on the real surface
On DESK or LAPTOP_X13, after any REA bump or sandbox change: `scripts/fork/verify-sandbox` (76-138 s measured on DESK, longer while other docker jobs run; any exit before the purge prints where the case was left). It compiles `scripts/fork/fixtures/smoke.c` (our build, tier 0), runs it through `rea-case new` → `rea-triage` (QEMU microVM) → `rea-cli search/decompile` (rootless docker + krun, Ghidra) → close/purge. Evidence: eight `PASS` lines and `verify-sandbox: OK`; a `FAIL` keeps the case in `~/rea/cases/verify-*` (`--keep` keeps it on success too).
