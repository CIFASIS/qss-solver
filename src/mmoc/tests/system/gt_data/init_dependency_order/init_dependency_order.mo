// Regression test: variable initializations (parameter bindings and start
// values) must be emitted in dependency order. They used to be emitted in
// symbol table (alphabetical) order, so a was computed from b before b was
// initialized, and x from a before a was.
model init_dependency_order
  parameter Real a = b + 1;
  parameter Real b = 2;
  Real x(start = a * 2);
equation
  der(x) = -x;
  annotation(
    experiment(
      MMO_Description="Initialization of variables that depend on other variables.",
      MMO_Solver=QSS2,
      MMO_Output={x},
      StartTime=0.0,
      StopTime=1.0,
      Tolerance={1e-3},
      AbsTolerance={1e-6}
    ));
end init_dependency_order;
