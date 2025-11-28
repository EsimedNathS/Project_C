from PIL import Image, ImageDraw

# Créer l'icône de coeur (vie)
heart = Image.new('RGBA', (32, 32), (0, 0, 0, 0))
draw = ImageDraw.Draw(heart)
# Dessiner un coeur
points = [(16, 8), (10, 2), (4, 2), (1, 5), (1, 10), (16, 28), (31, 10), (31, 5), (28, 2), (22, 2), (16, 8)]
draw.polygon(points, fill=(255, 50, 50, 255))
heart.save('heart.png')

# Créer l'icône de coeur grise (vie perdue)
heart_empty = Image.new('RGBA', (32, 32), (0, 0, 0, 0))
draw = ImageDraw.Draw(heart_empty)
draw.polygon(points, fill=(80, 80, 80, 255))
heart_empty.save('heart_empty.png')

# Créer l'icône de son activé
sound_on = Image.new('RGBA', (32, 32), (0, 0, 0, 0))
draw = ImageDraw.Draw(sound_on)
# Haut-parleur
draw.polygon([(8, 12), (8, 20), (14, 20), (20, 26), (20, 6), (14, 12)], fill=(50, 255, 50, 255))
# Ondes sonores
draw.arc((22, 10, 30, 22), 290, 70, fill=(50, 255, 50, 255), width=2)
draw.arc((24, 8, 32, 24), 290, 70, fill=(50, 255, 50, 255), width=2)
sound_on.save('sound_on.png')

# Créer l'icône de son désactivé
sound_off = Image.new('RGBA', (32, 32), (0, 0, 0, 0))
draw = ImageDraw.Draw(sound_off)
# Haut-parleur
draw.polygon([(8, 12), (8, 20), (14, 20), (20, 26), (20, 6), (14, 12)], fill=(255, 50, 50, 255))
# Croix
draw.line((22, 10, 30, 22), fill=(255, 50, 50, 255), width=3)
draw.line((22, 22, 30, 10), fill=(255, 50, 50, 255), width=3)
sound_off.save('sound_off.png')

print("Icônes créées avec succès!")
