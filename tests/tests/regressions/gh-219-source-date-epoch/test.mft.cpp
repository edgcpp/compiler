//type:fp
//options:--c++14
//script:./source_date_epoch
// The script sets SOURCE_DATE_EPOCH, which gives the time of the compilation
// (in UTC, whatever the time zone) for __DATE__ and __TIME__.
constexpr bool equal(const char *a, const char *b) {
  return *a == *b && (*a == '\0' || equal(a + 1, b + 1));
}
static_assert(equal(__DATE__, "Nov 14 2023"), "__DATE__");
static_assert(equal(__TIME__, "22:13:20"), "__TIME__");
