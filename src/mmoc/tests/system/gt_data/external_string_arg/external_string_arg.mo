// Regression test: string literals passed to external functions must be
// emitted as C string literals (quoted and escaped). They used to be emitted
// unquoted, e.g. read_value(data.txt), which is not valid C.
model external_string_arg
  function readValue
    input String fileName;
    output Real y;
    external "C" y = read_value(fileName) annotation(
                                Include="#include \"read_value.c\"");
  end readValue;
  parameter Real p;
  Real x;
initial algorithm
  p := readValue("data/\"values\".txt");
  x := p;
equation
  der(x) = -p * x;
  annotation(
    experiment(
      MMO_Description="String literal arguments of external functions.",
      MMO_Solver=QSS2,
      MMO_Output={x},
      StartTime=0.0,
      StopTime=1.0,
      Tolerance={1e-3},
      AbsTolerance={1e-6}
    ));
end external_string_arg;
