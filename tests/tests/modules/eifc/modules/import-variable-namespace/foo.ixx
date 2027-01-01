export module foo;

export constexpr int x = 1;

export namespace ns {
  export constexpr int z = 5;
  export constexpr int y = x;
}
