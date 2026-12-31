/**
 * Author: Claude
 * Date: 2026-12-31
 * License: CC0
 * Source: own idea; tested code is in LineInPolygon.h, which is not printed
 * Description: Which parts of the line $ab$ are inside a non-convex polygon? Walk along the line, and
 * keep two bools: is the polygon directly to the left ($L$) and to the right ($R$) of the line?
 * \begin{shortlist}
 * \item For each vertex $p$: side $c_p = (b-a) \times (p-a)$, position $s_p = (b-a) \cdot (p-a)$.
 * \item Edge $pq$ flips $L$ if exactly one of $c_p, c_q$ is $> 0$.
 * \item Edge $pq$ flips $R$ if exactly one of $c_p, c_q$ is $< 0$.
 * \item The flip is at position $s_p + (s_q-s_p) \cdot c_p/(c_p-c_q)$.
 * \item Sort the flips. Start with $L = R =$ false, do flips at the same position together.
 * \item Between flips, the line is inside (or on the boundary) iff $L$ or $R$.
 * \end{shortlist}
 * Segment $ab$ is inside if this holds from position $0$ to $|b-a|^2$.\\
 * Longest segment inside: try the lines through all pairs of vertices.\\
 * Shortest path inside: Dijkstra on the pairs of vertices that see each other.
 * Time: O(n \log n) per line
 */
