// Regression test: a scalar output variable used as an argument of an external
// call (instead of as its return value) must be passed by reference, so the
// external function can write it: get_value(a, &y). It used to be passed by
// value, get_value(a, y), and the output was never set.
model external_scalar_output_arg
  function getValue
    input Real a;
    output Real y;
    external "C" get_value(a, y) annotation(
                                Include="#include \"get_value.c\"");
  end getValue;
  parameter Real p;
  Real x;
initial algorithm
  p := getValue(2);
  x := p;
equation
  der(x) = -p * x;
  annotation(
    experiment(
      MMO_Description="Scalar output arguments of external functions.",
      MMO_Solver=QSS2,
      MMO_Output={x},
      StartTime=0.0,
      StopTime=1.0,
      Tolerance={1e-3},
      AbsTolerance={1e-6}
    ));
end external_scalar_output_arg;
