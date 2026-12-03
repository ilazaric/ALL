struct B1 {
  virtual ~B1() = default;
};

struct B2 {
  virtual int bar(int x) = 0;
  void boom() { bar(0); }
};

struct D : B1, B2 {
  virtual int foo() { return 0; }
  int bar(int x) override { return foo() + x; }
};

void use(bool x) {
  for (; x;) D{}.boom();
}

int main() { D{}.boom(); }
