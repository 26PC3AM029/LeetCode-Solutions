
class DSU:
    def __init__(self, n):
        self.parent = list(range(n))
        self.rank = [0] * n

    def find(self, x):
        if self.parent[x] != x:
            self.parent[x] = self.find(self.parent[x])
        return self.parent[x]

    def union(self, x, y):
        rx = self.find(x)
        ry = self.find(y)

        if rx == ry:
            return

        if self.rank[rx] < self.rank[ry]:
            rx, ry = ry, rx

        self.parent[ry] = rx

        if self.rank[rx] == self.rank[ry]:
            self.rank[rx] += 1


class Solution:
    def friendRequests(self, n, restrictions, requests):
        dsu = DSU(n)
        result = []

        for u, v in requests:
            ru = dsu.find(u)
            rv = dsu.find(v)

            # Already in the same component
            if ru == rv:
                result.append(True)
                continue

            can_merge = True

            # Check all restrictions
            for x, y in restrictions:
                rx = dsu.find(x)
                ry = dsu.find(y)

                if (rx == ru and ry == rv) or \
                   (rx == rv and ry == ru):
                    can_merge = False
                    break

            if can_merge:
                dsu.union(ru, rv)
                result.append(True)
            else:
                result.append(False)

        return result
