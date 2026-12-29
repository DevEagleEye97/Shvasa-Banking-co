const fs = require('fs');
const path = require('path');

if (!fs.existsSync('public')) {
  fs.mkdirSync('public');
}

const files = ['index.html', 'style.css', 'script.js'];
files.forEach(f => {
  const src = path.join(process.cwd(), f);
  const dest = path.join('public', f);
  if (fs.existsSync(src)) {
    fs.copyFileSync(src, dest);
  }
});

console.log('Build completed successfully. Files copied to public/');
