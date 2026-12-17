import pseudocode from "pseudocode";

const algorithm = String.raw`
\begin{algorithm}
\caption{Discrete palette selection}
\begin{algorithmic}
\INPUT Candidate distances $D$, palette size $n$
\STATE $P \gets (1,\ldots,n)$, $C \gets (n+1,\ldots,m)$
\IF{$n=1$ \OR $C$ is empty}
  \RETURN $P$
\ENDIF
\STATE $s(x,R) \gets \min_{p \in R} D[p,x]$
\REPEAT
  \STATE $\mathit{changed} \gets$ \FALSE
  \FOR{$i=1$ \TO $n$}
    \STATE $R \gets P \setminus \{P_i\}$
    \STATE $j \gets \operatorname*{arg\,max}_{x \in C}\, s(x,R)$
    \IF{$s(j,R) > s(P_i,R)$}
      \STATE Swap $P_i$ with $j$ in $C$
      \STATE $\mathit{changed} \gets$ \TRUE
    \ENDIF
  \ENDFOR
\UNTIL{\NOT $\mathit{changed}$}
\RETURN $P$
\end{algorithmic}
\end{algorithm}
`;

process.stdout.write(pseudocode.renderToString(algorithm, {
  lineNumber: true,
  noEnd: true,
  indentSize: "1em",
}));
