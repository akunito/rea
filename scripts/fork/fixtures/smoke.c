/* Tier-0 smoke target for scripts/fork/verify-sandbox: our own build, never a third-party binary. */
#include <stdio.h>
#include <string.h>

static const char marker[] = "rea-smoke-marker-7f3a";

int rea_smoke_check(const char *s) {
  return strcmp(s, marker) == 0 ? 0x5a17 : 0;
}

int main(int argc, char **argv) {
  if (argc > 1) printf("%d\n", rea_smoke_check(argv[1]));
  return 0;
}
