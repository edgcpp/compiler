//type:fp
//options:--c++14
//script:./source_date_epoch
// The script sets SOURCE_DATE_EPOCH to an invalid value, which is ignored, so
// __DATE__ gives the current date.
constexpr bool equal(const char *a, const char *b) {
  return *a == *b && (*a == '\0' || equal(a + 1, b + 1));
}
static_assert(!equal(__DATE__, "Nov 14 2023"), "__DATE__");
