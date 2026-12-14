// Regression test: the output files are written in batches of at most
// MAX_OPEN_FILES (1000) open files. With sampled outputs, every output used to
// be written in every batch, including the ones whose file belongs to another
// batch and is not open. Use one output more than a batch; only the outputs
// at the batch boundaries are checked.
model sampled_output_batches
  constant Integer N = 1001;
  Real x[N];
initial algorithm
  for i in 1:N loop
    x[i] := i;
  end for;
equation
  for i in 1:N loop
    der(x[i]) = -x[i];
  end for;
  annotation(
    experiment(
      MMO_Description="Sampled outputs written in more than one batch of output files.",
      MMO_Solver=QSS2,
      MMO_Output={x},
      MMO_OutputType=CI_Sampled,
      MMO_Period={0.1},
      StartTime=0.0,
      StopTime=1,
      Tolerance={1e-3},
      AbsTolerance={1e-6}
    ));
end sampled_output_batches;
