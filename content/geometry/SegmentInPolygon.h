/**
 * Author: Claude
 * Date: 2026-12-31
 * License: CC0
 * Source: own idea; tested code is in LineInPolygon.h, which is not printed
 * Description: Which parts of the line $ab$ are inside a non-convex polygon? Walk along the line with
 * two bools: is the polygon directly to the left ($L$) and right ($R$) of it?
 * \begin{shortlist}
 * \item For each vertex $p$: side $c_p = (b-a) \times (p-a)$, position $s_p = (b-a) \cdot (p-a)$.
 * \item Edge $pq$ flips $L$ if exactly one of $c_p, c_q$ is $> 0$, and $R$ if one is $< 0$.
 * \item The flip is at position $s_p + (s_q-s_p) \cdot c_p/(c_p-c_q)$.
 * \item Sort the flips. Start with $L = R =$ false, do equal positions together.
 * \item Inside (or on the boundary) iff $L$ or $R$. $a$ is at $0$, $b$ at $|b-a|^2$.
 * \end{shortlist}
 * Often simpler: only use polygon edges, and pairs $ab$ that no other edge touches, with the midpoint inside.
 * \begin{shortlist}
 * \item Shortest path: Dijkstra on these pairs.
 * \item Longest segment: extend them both ways, to the first edge strictly crossed or vertex where the
 * direction is outside the polygon's angle.
 * \end{shortlist}
 * Time: O(n \log n) per line
 */
