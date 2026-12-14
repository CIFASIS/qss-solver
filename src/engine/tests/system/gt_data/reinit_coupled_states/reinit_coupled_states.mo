// Regression test: when an event reinitializes a state and the state its
// derivative depends on (here x and vx, with der(x) = vx), the derivative
// recomputation of x must have the last word on its next time. The next time
// of every reinitialized state used to be computed in the same loop as the
// derivative recomputations, so the next time of x was computed after its
// derivative was updated with the new vx, from its stale slope. Expected
// result: x(t) = 1 + 5 * (t - 0.1) for t >= 0.1, i.e. x(1) = 5.5.
model reinit_coupled_states
  Real x, vx;
  discrete Real st;
initial algorithm
  st := 0.1;
equation
  der(x) = vx;
  der(vx) = 0;
algorithm
  when time >= st then
    reinit(x, 1);
    reinit(vx, 5);
  end when;
  annotation(
    experiment(
      MMO_Description="Reinit of a state and the state its derivative depends on.",
      MMO_Solver=QSS2,
      MMO_Output={x, vx},
      MMO_OutputType=CI_Sampled,
      MMO_Period={0.1},
      StartTime=0.0,
      StopTime=1,
      Tolerance={1e-5},
      AbsTolerance={1e-8}
    ));
end reinit_coupled_states;
