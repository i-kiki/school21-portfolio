123  git checkout -b key-branch
124  git branch
125  ls ai_help/key
126  cd ai_help/key
127  cd ..
128  cp main.key
129  ls
130  cp main.key main-2.key
131  ls
132  cd ..
133  git add ai_help/
134  git commit -m "Quest 7"
135  git push origin key-branch
136  git checkout -b feature/3-key
137  git add ai_help/
138  git commit -m "feature/3-key"
139  git push origin feature/3-key
140  cd ai_help/
141  cp main.key main-3.key
142  ls
143  cd ..
144  git add ai_help/
145  git commit -m "feature/3-key"
146  git push origin feature/3-key
147  git checkout key-branch
148  git branch
149  git add ai_help/
150  git commit -m "feature/3-key"
151  git pull origin key-branch
152  git merge feature/3-key
153  git checkout develop
154  git checkout -b release/1.0
155  git branch
156  git checkout develop
157  git merge key-branch
158  git checkout release/1.0
159  git merge develop
160  git checkout develop
161  cd ..
162  history

